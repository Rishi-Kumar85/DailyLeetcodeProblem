
class Cashier {
private:
    int n;
    int discount;
    int customerCount;

    vector<int> price;

public:

    Cashier(int n, int discount,
            vector<int>& products,
            vector<int>& prices) {

        this->n = n;
        this->discount = discount;

        customerCount = 0;

        // Store product prices using product ID
        price.resize(201, 0);

        for (int i = 0; i < products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product,
                   vector<int> amount) {

        // Count current customer
        customerCount++;

        double bill = 0;

        // Calculate total bill
        for (int i = 0; i < product.size(); i++) {
            bill += price[product[i]] * amount[i];
        }

        // Apply discount to every nth customer
        if (customerCount % n == 0) {
            bill = bill * (100 - discount) / 100.0;
        }

        return bill;
    }
};
