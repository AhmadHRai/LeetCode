class Cashier {
    double factor;
    int n;
    int rem;
    uint16_t price[201];

public:
    Cashier(int n, int discount, const vector<int>& products, const vector<int>& prices)
    : factor((100 - discount) / 100.0), n(n), rem(n) {
        const size_t m = products.size();
        for (size_t i = 0; i < m; ++i) {
            price[products[i]] = static_cast<uint16_t>(prices[i]);
        }
    }

    double getBill(const vector<int>& product, const vector<int>& amount) {
        int subtotal = 0;
        const size_t k = product.size();
        for (size_t i = 0; i < k; ++i) {
            subtotal += price[product[i]] * amount[i];
        }

        if (--rem == 0) {
            rem = n;
            return subtotal * factor;
        }
        return static_cast<double>(subtotal);
    }

};

/\*\*

- Your Cashier object will be instantiated and called as such:
- Cashier\* obj = new Cashier(n, discount, products, prices);
- double param_1 = obj->getBill(product,amount);
\*/
