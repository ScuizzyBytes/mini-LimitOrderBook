#include <iostream>
#include <map>
#include <deque>
#include <unordered_map>
#include <iomanip>
#include <cstdint>
#include <algorithm>
#include <cstdlib>

using namespace std;

enum class Side { Buy, Sell };

struct Order {
    uint64_t orderId;
    Side side;
    int64_t price;
    uint64_t quantity;
};

class OrderBook {
private:
    map<int64_t, deque<Order>, greater<int64_t>> bids_;
    map<int64_t, deque<Order>> asks_;
    unordered_map<uint64_t, pair<Side, int64_t>> index_;

    static void print_price(int64_t ticks) {
        int64_t whole = ticks / 100;
        int64_t frac = std::abs(ticks % 100);
        cout << whole << '.' << setw(2) << setfill('0') << frac;
    }

public:

    void add_order(uint64_t orderId, Side side, int64_t price, uint64_t quantity) {
        if (side == Side::Buy) {
            while (quantity > 0 && !asks_.empty() && asks_.begin()->first <= price) {
                auto it = asks_.begin();
                auto& q = it->second;
                while (quantity > 0 && !q.empty()) {
                    Order& o = q.front();
                    uint64_t fill = min(quantity, o.quantity);
                    cout << "FILL BUY: " <<orderId << " with SELL: " << o.orderId << " qty: " << fill << " @ ";
                    print_price(it->first);
                    cout << "\n";
                    quantity -= fill;
                    o.quantity -= fill;
                    if (o.quantity == 0) {
                        index_.erase(o.orderId);
                        q.pop_front();
                    }
                }
                if (q.empty()) asks_.erase(it);
            }
            if (quantity > 0) {
                bids_[price].push_back({orderId, side, price, quantity});
                index_[orderId] = {side, price};
            }
        } else {
            while (quantity > 0 && !bids_.empty() && bids_.begin()->first >= price) {
                auto it = bids_.begin();
                auto& q = it->second;
                while (quantity > 0 && !q.empty()) {
                    Order& o = q.front();
                    uint64_t fill = min(quantity, o.quantity);
                    cout << "FILL SELL: " << orderId << " with BUY: " << o.orderId << " qty: " << fill << " @ ";
                    print_price(it->first);
                    cout << "\n";
                    quantity -= fill;
                    o.quantity -= fill;
                    if (o.quantity == 0) {
                        index_.erase(o.orderId);
                        q.pop_front();
                    }
                }
                if (q.empty()) bids_.erase(it);
            }
            if (quantity > 0) {
                asks_[price].push_back({orderId, side, price, quantity});
                index_[orderId] = {side, price};
            }
        }
    }

    void print_book() const {
        cout << "\n-------- Order Book --------\nASKS: ";
        for (auto it = asks_.rbegin(); it != asks_.rend(); ++it) {
            uint64_t sum = 0;
            for (const auto& o : it->second) {
                sum += o.quantity;
            }
            cout << " ";
            print_price(it->first);
            cout << "\nqty: " << sum << endl;
        }
        cout << "\nBIDS: ";
        for (const auto& [price, q] : bids_) {
            uint64_t sum = 0;
            for (const auto& o : q) {
                sum += o.quantity;
            }
            cout << " ";
            print_price(price);
            cout << "\nqty: " << sum << endl;
        }
        cout << "-----------------------------\n" << endl;

    }

};

int main() {
    
    OrderBook ob;
    ob.add_order(1, Side::Buy, 10000, 10);
    ob.add_order(2, Side::Sell, 9900, 5);
    ob.add_order(3, Side::Sell, 10000, 10);
    ob.add_order(4, Side::Buy, 10100, 15);
    ob.print_book();

    return 0;
}
