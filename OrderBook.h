#ifndef ORDERBOOK
#define ORDERBOOK

#include <iostream>
#include <string>
#include <vector>

struct Order {
    float price;
    int original_quantity;
    int current_quantity;
    int remaining_quantity;
    int orderID;
};

std::vector<Order> Bids;
std::vector<Order> Asks;

void BidsPush(Order Bid, std::vector<Order> Bids) {
    Bids.push_back(Bid);
    Bid.orderID = Bids.size();
}

void AsksPush(Order Ask, std::vector<Order> Asks) {
    Asks.push_back(Ask);
    Ask.orderID = Asks.size();
}

void MarketView(std::vector<Order> Bids, std::vector<Order> Asks) {
    for (int i = 0; i < Bids.size(); i++) {
        std::cout << Bids[i].price << " @ " << Bids[i].remaining_quantity << " | " << Asks[i].price << " @ " << Asks[i].remaining_quantity << std::endl;
    }
}

#endif