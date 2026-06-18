#include "FileManager.hpp"
#include "ProductManager.hpp"
#include "RecommendationEngine.hpp"
#include "Statistics.hpp"
#include "User.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const string PRODUCT_FILE = "data/products.txt";
const string ORDER_FILE = "data/orders.txt";
const string INTERACTION_FILE = "data/interactions.txt";

int readInt(const string& message) {
    string input;
    int value;

    while (true) {
        cout << message;
        getline(cin, input);
        stringstream ss(input);

        if (ss >> value && ss.eof()) {
            return value;
        }

        cout << "Invalid input. Please enter an integer.\n";
    }
}

double readDouble(const string& message) {
    string input;
    double value;

    while (true) {
        cout << message;
        getline(cin, input);
        stringstream ss(input);

        if (ss >> value && ss.eof()) {
            return value;
        }

        cout << "Invalid input. Please enter a number.\n";
    }
}

string readString(const string& message) {
    string input;
    cout << message;
    getline(cin, input);
    return input;
}

void saveAll(const ProductManager& productManager,
             const vector<Order>& orders,
             const InteractionTable& interactions) {
    FileManager::saveProducts(PRODUCT_FILE, productManager.getProducts());
    FileManager::saveOrders(ORDER_FILE, orders);
    FileManager::saveInteractions(INTERACTION_FILE, interactions);
}

int getNextOrderId(const vector<Order>& orders) {
    int maxId = 0;
    for (const Order& order : orders) {
        if (order.getOrderId() > maxId) {
            maxId = order.getOrderId();
        }
    }
    return maxId + 1;
}

void addViewInteraction(InteractionTable& interactions, int customerId, int productId) {
    Interaction& interaction = interactions[customerId][productId];
    interaction.customerId = customerId;
    interaction.productId = productId;
    interaction.viewCount++;
}

void addPurchaseInteraction(InteractionTable& interactions, int customerId, int productId, int quantity) {
    Interaction& interaction = interactions[customerId][productId];
    interaction.customerId = customerId;
    interaction.productId = productId;
    interaction.purchaseCount += quantity;
}

void printProductDetail(const Product& product) {
    cout << "\n================ PRODUCT DETAIL ================\n";
    cout << "ID       : " << product.getId() << endl;
    cout << "Name     : " << product.getName() << endl;
    cout << "Category : " << product.getCategory() << endl;
    cout << "Price    : " << fixed << setprecision(0) << product.getPrice() << endl;
    cout << "Stock    : " << product.getStock() << endl;
    cout << "Views    : " << product.getViewCount() << endl;
    cout << "Sold     : " << product.getPurchaseCount() << endl;
    cout << "Status   : " << (product.getStock() > 0 ? "Available" : "Out of stock") << endl;
    cout << "================================================\n";
}

bool addProductToCartById(Customer& customer, ProductManager& productManager, int productId) {
    Product* product = productManager.findProductById(productId);

    if (product == nullptr) {
        cout << "Product not found.\n";
        return false;
    }

    int quantity = readInt("Enter quantity: ");
    if (quantity <= 0) {
        cout << "Quantity must be positive.\n";
        return false;
    }

    int currentQuantityInCart = customer.getCart().getQuantity(productId);
    if (currentQuantityInCart + quantity > product->getStock()) {
        cout << "Not enough stock. Current stock: " << product->getStock()
             << ", already in cart: " << currentQuantityInCart << endl;
        return false;
    }

    customer.getCart().addItem(productId, quantity);
    cout << "Added to cart successfully.\n";
    return true;
}

void openProductDetail(Customer& customer, ProductManager& productManager,
                       InteractionTable& interactions, int productId) {
    Product* product = productManager.findProductById(productId);

    if (product == nullptr) {
        cout << "Product not found. Please choose an ID from the product list.\n";
        return;
    }

    product->increaseViewCount();
    addViewInteraction(interactions, customer.getId(), productId);
    printProductDetail(*product);

    int addChoice = readInt("Add this product to cart? Enter 1 for Yes, 0 for No: ");
    if (addChoice == 1) {
        addProductToCartById(customer, productManager, productId);
    }
}

void browseProducts(Customer& customer, ProductManager& productManager,
                    InteractionTable& interactions) {
    productManager.displayProducts();

    if (productManager.getProducts().empty()) {
        return;
    }

    cout << "\nEnter a product ID to view its detail, or enter 0 to go back.\n";
    int productId = readInt("Product ID: ");
    if (productId == 0) {
        return;
    }

    openProductDetail(customer, productManager, interactions, productId);
}

void viewProductDetail(Customer& customer, ProductManager& productManager,
                       InteractionTable& interactions) {
    productManager.displayProducts();

    if (productManager.getProducts().empty()) {
        return;
    }

    int productId = readInt("\nEnter product ID to view detail, or enter 0 to go back: ");
    if (productId == 0) {
        return;
    }

    openProductDetail(customer, productManager, interactions, productId);
}

void searchProducts(Customer& customer, ProductManager& productManager,
                    InteractionTable& interactions) {
    string keyword = readString("Enter keyword or category: ");
    vector<Product> result = productManager.searchByKeyword(keyword);
    productManager.displayProductList(result);

    if (result.empty()) {
        return;
    }

    int productId = readInt("\nEnter product ID to view detail, or enter 0 to go back: ");
    if (productId != 0) {
        openProductDetail(customer, productManager, interactions, productId);
    }
}

void filterProductsByCategory(Customer& customer, ProductManager& productManager,
                              InteractionTable& interactions) {
    vector<string> categories = productManager.getCategories();

    if (categories.empty()) {
        cout << "No categories available.\n";
        return;
    }

    cout << "\nAvailable categories:\n";
    for (const string& category : categories) {
        cout << "- " << category << endl;
    }

    string category = readString("Enter category: ");
    vector<Product> result = productManager.filterByCategory(category);
    productManager.displayProductList(result);

    if (result.empty()) {
        return;
    }

    int productId = readInt("\nEnter product ID to view detail, or enter 0 to go back: ");
    if (productId != 0) {
        openProductDetail(customer, productManager, interactions, productId);
    }
}

void addProductToCart(Customer& customer, ProductManager& productManager) {
    productManager.displayProducts();

    if (productManager.getProducts().empty()) {
        return;
    }

    int productId = readInt("\nEnter product ID to add, or enter 0 to go back: ");
    if (productId == 0) {
        return;
    }

    addProductToCartById(customer, productManager, productId);
}

void removeProductFromCart(Customer& customer, const ProductManager& productManager) {
    customer.getCart().display(productManager.getProducts());

    if (customer.getCart().isEmpty()) {
        return;
    }

    int productId = readInt("Enter product ID to remove: ");
    if (customer.getCart().removeItem(productId)) {
        cout << "Removed from cart successfully.\n";
    } else {
        cout << "Product is not in cart.\n";
    }
}

void updateCartQuantity(Customer& customer, ProductManager& productManager) {
    customer.getCart().display(productManager.getProducts());

    if (customer.getCart().isEmpty()) {
        return;
    }

    int productId = readInt("Enter product ID to update: ");
    Product* product = productManager.findProductById(productId);

    if (product == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    int quantity = readInt("Enter new quantity. Enter 0 to remove: ");
    if (quantity < 0) {
        cout << "Quantity cannot be negative.\n";
        return;
    }

    if (quantity > product->getStock()) {
        cout << "Not enough stock. Current stock: " << product->getStock() << endl;
        return;
    }

    if (customer.getCart().updateQuantity(productId, quantity)) {
        cout << "Cart updated successfully.\n";
    } else {
        cout << "Product is not in cart.\n";
    }
}

void checkout(Customer& customer, ProductManager& productManager,
              vector<Order>& orders, InteractionTable& interactions) {
    Cart& cart = customer.getCart();

    if (cart.isEmpty()) {
        cout << "Your cart is empty.\n";
        return;
    }

    cart.display(productManager.getProducts());
    int confirm = readInt("Confirm checkout? Enter 1 for Yes, 0 for No: ");
    if (confirm != 1) {
        cout << "Checkout cancelled.\n";
        return;
    }

    for (const CartItem& item : cart.getItems()) {
        Product* product = productManager.findProductById(item.productId);
        if (product == nullptr) {
            cout << "Checkout failed. Product ID " << item.productId << " no longer exists.\n";
            return;
        }
        if (!product->isAvailable(item.quantity)) {
            cout << "Checkout failed. Not enough stock for " << product->getName() << ".\n";
            return;
        }
    }

    double total = cart.calculateTotal(productManager.getProducts());
    vector<OrderItem> orderItems;

    for (const CartItem& cartItem : cart.getItems()) {
        Product* product = productManager.findProductById(cartItem.productId);
        product->reduceStock(cartItem.quantity);
        product->increasePurchaseCount(cartItem.quantity);
        addPurchaseInteraction(interactions, customer.getId(), cartItem.productId, cartItem.quantity);
        orderItems.push_back(OrderItem(cartItem.productId, cartItem.quantity));
    }

    int orderId = getNextOrderId(orders);
    Order order(orderId, customer.getId(), orderItems, total, getCurrentDateTime());
    orders.push_back(order);
    cart.clear();

    cout << "\nCheckout successful!\n";
    cout << "Order ID: " << orderId << endl;
    cout << "Total price: " << fixed << setprecision(0) << total << endl;
}

void viewOrderHistory(const Customer& customer, const vector<Order>& orders) {
    bool found = false;

    cout << "\n================ ORDER HISTORY ================\n";
    for (const Order& order : orders) {
        if (order.getCustomerId() == customer.getId()) {
            order.display();
            cout << "------------------------------------------------\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No orders found for this customer.\n";
    }
}

void showRecommendations(const Customer& customer,
                         const ProductManager& productManager,
                         const InteractionTable& interactions) {
    int topN = readInt("How many products do you want to recommend? ");
    if (topN <= 0) {
        cout << "The number of recommendations must be positive.\n";
        return;
    }

    vector<Recommendation> recommendations = RecommendationEngine::recommendTopN(
        productManager.getProducts(), interactions, customer.getId(), topN
    );

    if (recommendations.empty()) {
        cout << "No recommendations available.\n";
        return;
    }

    cout << "\n================ RECOMMENDATIONS ================\n";
    cout << left << setw(5) << "ID"
         << setw(28) << "Name"
         << setw(18) << "Category"
         << setw(14) << "Price"
         << setw(8) << "Stock"
         << setw(8) << "Score" << endl;
    cout << "--------------------------------------------------------------------------------\n";

    for (const Recommendation& recommendation : recommendations) {
        const Product& product = recommendation.product;
        cout << left << setw(5) << product.getId()
             << setw(28) << product.getName()
             << setw(18) << product.getCategory()
             << setw(14) << fixed << setprecision(0) << product.getPrice()
             << setw(8) << product.getStock()
             << setw(8) << fixed << setprecision(2) << recommendation.score << endl;
    }
}

void customerMenu(ProductManager& productManager,
                  vector<Order>& orders,
                  InteractionTable& interactions) {
    int customerId = readInt("Enter customer ID: ");
    string username = readString("Enter customer name: ");
    if (username.empty()) {
        username = "customer" + to_string(customerId);
    }

    Customer customer(customerId, username);

    int choice;
    do {
        cout << "\n================ CUSTOMER MENU ================\n";
        cout << "Logged in as: " << customer.getUsername() << " (ID: " << customer.getId() << ")\n";
        cout << "1. Browse products\n";
        cout << "2. Search products\n";
        cout << "3. Filter products by category\n";
        cout << "4. View product detail by ID\n";
        cout << "5. Add product to cart\n";
        cout << "6. Remove product from cart\n";
        cout << "7. Update cart quantity\n";
        cout << "8. View cart\n";
        cout << "9. Checkout\n";
        cout << "10. View order history\n";
        cout << "11. Get recommendations\n";
        cout << "0. Back to main menu\n";
        choice = readInt("Choose: ");

        switch (choice) {
            case 1:
                browseProducts(customer, productManager, interactions);
                saveAll(productManager, orders, interactions);
                break;
            case 2:
                searchProducts(customer, productManager, interactions);
                saveAll(productManager, orders, interactions);
                break;
            case 3:
                filterProductsByCategory(customer, productManager, interactions);
                saveAll(productManager, orders, interactions);
                break;
            case 4:
                viewProductDetail(customer, productManager, interactions);
                saveAll(productManager, orders, interactions);
                break;
            case 5:
                addProductToCart(customer, productManager);
                break;
            case 6:
                removeProductFromCart(customer, productManager);
                break;
            case 7:
                updateCartQuantity(customer, productManager);
                break;
            case 8:
                customer.getCart().display(productManager.getProducts());
                break;
            case 9:
                checkout(customer, productManager, orders, interactions);
                saveAll(productManager, orders, interactions);
                break;
            case 10:
                viewOrderHistory(customer, orders);
                break;
            case 11:
                showRecommendations(customer, productManager, interactions);
                break;
            case 0:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void adminSearchProducts(const ProductManager& productManager) {
    string keyword = readString("Enter keyword or category: ");
    vector<Product> result = productManager.searchByKeyword(keyword);
    productManager.displayProductList(result);
}

void adminAddProduct(ProductManager& productManager) {
    int id = productManager.getNextProductId();
    string name = readString("Enter product name: ");
    string category = readString("Enter category: ");
    double price = readDouble("Enter price: ");
    int stock = readInt("Enter stock: ");

    if (name.empty() || category.empty() || price < 0 || stock < 0) {
        cout << "Invalid product information.\n";
        return;
    }

    productManager.addProduct(Product(id, name, category, price, stock));
    cout << "Product added successfully with ID: " << id << endl;
}

void adminEditProduct(ProductManager& productManager) {
    productManager.displayProducts();

    int id = readInt("\nEnter product ID to edit, or enter 0 to go back: ");
    if (id == 0) {
        return;
    }

    Product* product = productManager.findProductById(id);
    if (product == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Current product information:";
    printProductDetail(*product);

    string name = readString("Enter new name. Leave blank to keep current: ");
    string category = readString("Enter new category. Leave blank to keep current: ");
    double price = readDouble("Enter new price. Enter -1 to keep current: ");
    int stock = readInt("Enter new stock. Enter -1 to keep current: ");

    if (name.empty()) {
        name = product->getName();
    }
    if (category.empty()) {
        category = product->getCategory();
    }
    if (price < 0) {
        price = product->getPrice();
    }
    if (stock < 0) {
        stock = product->getStock();
    }

    if (productManager.editProduct(id, name, category, price, stock)) {
        cout << "Product updated successfully.\n";
    } else {
        cout << "Update failed.\n";
    }
}

void adminDeleteProduct(ProductManager& productManager) {
    productManager.displayProducts();

    int id = readInt("\nEnter product ID to delete, or enter 0 to go back: ");
    if (id == 0) {
        return;
    }

    Product* product = productManager.findProductById(id);
    if (product == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    cout << "You are about to delete: " << product->getName() << endl;
    int confirm = readInt("Confirm delete? Enter 1 for Yes, 0 for No: ");
    if (confirm != 1) {
        cout << "Delete cancelled.\n";
        return;
    }

    if (productManager.deleteProduct(id)) {
        cout << "Product deleted successfully.\n";
    } else {
        cout << "Delete failed.\n";
    }
}

void showProductStatisticTable(const vector<Product>& products) {
    if (products.empty()) {
        cout << "No data available.\n";
        return;
    }

    cout << left << setw(5) << "ID"
         << setw(28) << "Name"
         << setw(18) << "Category"
         << setw(8) << "Views"
         << setw(8) << "Sold" << endl;
    cout << "-------------------------------------------------------------------\n";

    for (const Product& product : products) {
        cout << left << setw(5) << product.getId()
             << setw(28) << product.getName()
             << setw(18) << product.getCategory()
             << setw(8) << product.getViewCount()
             << setw(8) << product.getPurchaseCount() << endl;
    }
}

void showLowStockProducts(const ProductManager& productManager) {
    cout << "\nProducts with stock <= 5:\n";
    bool found = false;

    for (const Product& product : productManager.getProducts()) {
        if (product.getStock() <= 5) {
            cout << "- " << product.getName()
                 << " | ID: " << product.getId()
                 << " | Stock: " << product.getStock() << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No low-stock products.\n";
    }
}

void adminViewStatistics(const ProductManager& productManager,
                         const InteractionTable& interactions) {
    int choice;
    do {
        cout << "\n================ SYSTEM STATISTICS ================\n";
        cout << "1. Most viewed products\n";
        cout << "2. Best-selling products\n";
        cout << "3. Active users\n";
        cout << "4. Low-stock products\n";
        cout << "0. Back\n";
        choice = readInt("Choose: ");

        switch (choice) {
            case 1: {
                vector<Product> mostViewed = Statistics::getMostViewedProducts(productManager.getProducts(), 5);
                cout << "\nTop most viewed products:\n";
                showProductStatisticTable(mostViewed);
                break;
            }
            case 2: {
                vector<Product> bestSelling = Statistics::getBestSellingProducts(productManager.getProducts(), 5);
                cout << "\nTop best-selling products:\n";
                showProductStatisticTable(bestSelling);
                break;
            }
            case 3: {
                vector<pair<int, int>> activeUsers = Statistics::getActiveUsers(interactions, 5);
                cout << "\nTop active users:\n";
                cout << left << setw(15) << "Customer ID" << setw(15) << "Actions" << endl;
                cout << "------------------------------\n";
                for (const auto& user : activeUsers) {
                    cout << left << setw(15) << user.first << setw(15) << user.second << endl;
                }
                if (activeUsers.empty()) {
                    cout << "No user activity yet.\n";
                }
                break;
            }
            case 4:
                showLowStockProducts(productManager);
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void adminMenu(ProductManager& productManager,
               vector<Order>& orders,
               InteractionTable& interactions) {
    Admin admin(100, "admin");

    int choice;
    do {
        cout << "\n================ ADMIN MENU ================\n";
        cout << "Logged in as: " << admin.getUsername() << "\n";
        cout << "1. View all products\n";
        cout << "2. Search products\n";
        cout << "3. Add product\n";
        cout << "4. Edit product\n";
        cout << "5. Delete product\n";
        cout << "6. View system statistics\n";
        cout << "0. Back to main menu\n";
        choice = readInt("Choose: ");

        switch (choice) {
            case 1:
                productManager.displayProducts();
                break;
            case 2:
                adminSearchProducts(productManager);
                break;
            case 3:
                adminAddProduct(productManager);
                saveAll(productManager, orders, interactions);
                break;
            case 4:
                adminEditProduct(productManager);
                saveAll(productManager, orders, interactions);
                break;
            case 5:
                adminDeleteProduct(productManager);
                saveAll(productManager, orders, interactions);
                break;
            case 6:
                adminViewStatistics(productManager, interactions);
                break;
            case 0:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

int main() {
    ProductManager productManager;
    productManager.setProducts(FileManager::loadProducts(PRODUCT_FILE));

    if (productManager.getProducts().empty()) {
        productManager.setProducts(FileManager::createSampleProducts());
        FileManager::saveProducts(PRODUCT_FILE, productManager.getProducts());
    }

    vector<Order> orders = FileManager::loadOrders(ORDER_FILE);
    InteractionTable interactions = FileManager::loadInteractions(INTERACTION_FILE);

    int choice;
    do {
        cout << "\n====================================================\n";
        cout << " SMART E-COMMERCE SYSTEM WITH RECOMMENDATION ENGINE\n";
        cout << "====================================================\n";
        cout << "1. Customer mode\n";
        cout << "2. Admin mode\n";
        cout << "0. Save and exit\n";
        choice = readInt("Choose: ");

        switch (choice) {
            case 1:
                customerMenu(productManager, orders, interactions);
                break;
            case 2:
                adminMenu(productManager, orders, interactions);
                break;
            case 0:
                saveAll(productManager, orders, interactions);
                cout << "Data saved. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
