#include <vector>
#include <iostream>
#include <string>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <map>
#include <queue>
#include <algorithm>
#include <tuple>
#include <functional>
#include <cstring>

using namespace std;

/*
    LC 1357 - Apply Discount Every n Orders
    https://leetcode.com/problems/apply-discount-every-n-orders/
    @status: self
    @created: 2026-12-02 16:36

    There is a supermarket that is frequented by many customers. The products sold at the supermarket are represented as two parallel integer arrays products and prices, where the i^th product has an ID of products[i] and a price of prices[i].

    When a customer is paying, their bill is represented as two parallel integer arrays product and amount, where the j^th product they purchased has an ID of product[j], and amount[j] is how much of the product they bought. Their subtotal is calculated as the sum of each amount[j] * (price of the j^th product).

    The supermarket decided to have a sale. Every n^th customer paying for their groceries will be given a percentage discount. The discount amount is given by discount, where they will be given discount percent off their subtotal. More formally, if their subtotal is bill, then they would actually pay bill * ((100 - discount) / 100).

    Implement the Cashier class:

    - Cashier(int n, int discount, int[] products, int[] prices) Initializes the object with n, the discount, and the products and their prices.
    - double getBill(int[] product, int[] amount) Returns the final total of the bill with the discount applied (if any). Answers within 10^-5 of the actual value will be accepted.

    Example 1:

    Input
    ["Cashier","getBill","getBill","getBill","getBill","getBill","getBill","getBill"]
    [[3,50,[1,2,3,4,5,6,7],[100,200,300,400,300,200,100]],[[1,2],[1,2]],[[3,7],[10,10]],[[1,2,3,4,5,6,7],[1,1,1,1,1,1,1]],[[4],[10]],[[7,3],[10,10]],[[7,5,3,1,6,4,2],[10,10,10,9,9,9,7]],[[2,3,5],[5,3,2]]]
    Output
    [null,500.0,4000.0,800.0,4000.0,4000.0,7350.0,2500.0]
    Explanation
    Cashier cashier = new Cashier(3,50,[1,2,3,4,5,6,7],[100,200,300,400,300,200,100]);

    cashier.getBill([1,2],[1,2]);
    // return 500.0. 1^st customer, no discount.
    // bill = 1 * 100 + 2 * 200 = 500.

    cashier.getBill([3,7],[10,10]);
    // return 4000.0. 2^nd customer, no discount.
    // bill = 10 * 300 + 10 * 100 = 4000.

    cashier.getBill([1,2,3,4,5,6,7],[1,1,1,1,1,1,1]);
    // return 800.0. 3^rd customer, 50% discount.
    // Original bill = 1600
    // Actual bill = 1600 * ((100 - 50) / 100) = 800.

    cashier.getBill([4],[10]);
    // return 4000.0. 4^th customer, no discount.

    cashier.getBill([7,3],[10,10]);
    // return 4000.0. 5^th customer, no discount.

    cashier.getBill([7,5,3,1,6,4,2],[10,10,10,9,9,9,7]);
    // return 7350.0. 6^th customer, 50% discount.
    // Original bill = 14700
    // Actual bill = 14700 * ((100 - 50) / 100) = 7350.

    cashier.getBill([2,3,5],[5,3,2]);
    // return 2500.0.  7^th customer, no discount.

    Constraints:

    - 1 <= n <= 10^4
    - 0 <= discount <= 100
    - 1 <= products.length <= 200
    - prices.length == products.length
    - 1 <= products[i] <= 200
    - 1 <= prices[i] <= 1000
    - The elements in products are unique.
    - 1 <= product.length <= products.length
    - amount.length == product.length
    - product[j] exists in products.
    - 1 <= amount[j] <= 1000
    - The elements of product are unique.
    - At most 1000 calls will be made to getBill.
    - Answers within 10^-5 of the actual value will be accepted.
*/
/*
    Best solution: price lookup table + order counter

    Complexity:
        Time:  O(N) constructor; O(P) per getBill, P = products in that order — one hash lookup each.
        Space: O(N) — the product -> price table.

    Approach (detail):
        1. Store product -> price in a hash map once (or a direct array, ids <= 200).
        2. Keep a counter of served customers.
        3. For each bill, sum price * amount in a 64-bit integer.
        4. Every n-th customer pays bill * (100 - discount) / 100; others pay the plain bill.
*/
/*
    Your solution: unordered_map prices + counter modulo n

    Complexity:
        Time:  O(N) constructor; O(P) per getBill.
        Space: O(N) for price_map.

    Approach:
        1. The constructor fills price_map[products[i]] = prices[i].
        2. getBill sums price_map[product[i]] * amount[i] into the long long `bill`.
        3. `++counter % n == 0` selects the n-th customer and applies (100 - discount) / 100.

    Verdict: MATCHES BEST — same algorithm as the documented optimum.
*/
class Cashier {
    private:
        int counter = 0;
        int n;
        int discount;
        unordered_map<int, int> price_map;

    public:
        Cashier(int n, int discount, vector<int>& products, vector<int>& prices) : n(n), discount(discount){
            for (int i = 0; i < (int)products.size(); ++i){
                price_map[products[i]] = prices[i];
            }
        }

        double getBill(vector<int> product, vector<int> amount) {
            long long bill = 0;
            for (int i = 0; i < (int)product.size(); ++i){
                bill += 1LL * price_map[product[i]] * amount[i];
            }
            return (++counter % n == 0) ? (1. * bill * (100 - discount) / 100) : bill;
        }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */

auto init = [](){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    return 'c';
}();

int main(){
    // test-lc:begin
    // test-lc:end
    return 0;
}
