# 104240384 - Nguyễn Hoàng Gia An
# Project 2 - Smart E-Commerce System with Recommendation Engine

This is a C++ console application using Object-Oriented Programming. It simulates a small e-commerce system where customers can browse products, manage a cart, checkout, and receive product recommendations. Administrators can manage products and view system statistics.

## Implemented features

### Customer features

- Browse product list
- Search products by keyword or category
- Filter products by category
- View product details
- Add products to cart
- Remove products from cart
- Update item quantity
- Checkout from cart
- Calculate total price
- Store order history
- Receive Top N recommendations

### Admin features

- View all products
- Search products
- Add products
- Edit products
- Delete products with confirmation
- View most viewed products
- View best-selling products
- View active users
- View low-stock products

### Recommendation engine

The recommendation score follows the required formula:

```text
score = view_count * 0.2 + purchase_count * 0.8 + category_bonus
```

The program uses the customer's interaction history:

- A viewed category gives a small bonus.
- A purchased category gives a higher bonus.
- Products with no stock are not recommended.
- New customers receive recommendations based on global product popularity.

### File storage

Data is stored in TXT files:

```text
data/products.txt
data/orders.txt
data/interactions.txt
```

Product data format:

```text
id|name|category|price|stock|viewCount|purchaseCount
```

Order data format:

```text
orderId|customerId|productId:quantity,totalPrice|dateTime
```

Interaction data format:

```text
customerId|productId|viewCount|purchaseCount
```

## Run Project 2

### Windows PowerShell

```powershell
cd project2-ecommerce
g++ -std=c++17 src\Product.cpp src\Cart.cpp src\Order.cpp src\User.cpp src\ProductManager.cpp src\FileManager.cpp src\RecommendationEngine.cpp src\Statistics.cpp main.cpp -I include -o project2.exe
.\project2.exe
```

### Git Bash / Linux / macOS

```bash
cd project2-ecommerce
g++ -std=c++17 src/Product.cpp src/Cart.cpp src/Order.cpp src/User.cpp src/ProductManager.cpp src/FileManager.cpp src/RecommendationEngine.cpp src/Statistics.cpp main.cpp -I include -o project2
./project2
```

## Suggested demo flow

1. Choose Customer mode.
2. Enter customer ID, for example `1`.
3. Browse products and open a product detail.
4. Add a product to cart.
5. View cart.
6. Checkout.
7. Get recommendations.
8. Go to Admin mode.
9. View product statistics.
10. Try product search or edit product information.
