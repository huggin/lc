class Cashier {
  int n;
  int discount;
  unordered_map<int, int> prices;
  int curr;

public:
  Cashier(int n, int discount, vector<int> &products, vector<int> &prices)
      : n(n), discount(discount), curr(0) {
    for (int i = 0; i < products.size(); ++i) {
      this->prices[products[i]] = prices[i];
    }
  }

  double getBill(vector<int> product, vector<int> amount) {
    double total = 0.0;
    for (int i = 0; i < product.size(); ++i) {
      total += prices[product[i]] * amount[i];
    }
    if ((++curr) % n == 0) {
      total = total * (100 - discount) / 100;
    }
    return total;
  }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
