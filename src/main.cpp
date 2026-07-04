#include <iostream>
#include <fstream>
#include <sstream>
#include "book.hpp"

Side parseSide(const std::string& s) { return s == "B" ? Side::Buy : Side::Sell; }
Type parseType(const std::string& s) { return s == "M" ? Type::Market : Type::Limit; }

int main() {
    Book book;
    std::ifstream file("orders.csv");
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;              // skip blank/trailing lines
        std::stringstream ss(line);
        std::string id, side, type, price, qty;
        std::getline(ss, id,    ',');
        std::getline(ss, side,  ',');
        std::getline(ss, type,  ',');
        std::getline(ss, price, ',');
        std::getline(ss, qty,   ',');

        if (type == "C") { book.cancel(std::stoull(id)); continue; }

        Order o{std::stoull(id), parseSide(side), parseType(type),
                std::stoll(price), (uint32_t)std::stoul(qty)};

        for (auto& t : book.submit(o))
            std::cout << "TRADE " << t.quantity << " @ " << t.price
                      << " (taker " << t.taker_id << ", maker " << t.maker_id << ")\n";
    }
}