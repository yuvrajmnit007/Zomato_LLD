#include <iostream>
#include "ZomatoApp.h"
using namespace std;

int main() {
    // Create ZomatoApp Object
    ZomatoApp* Zomato = new ZomatoApp();

    // Simulate a user coming in (Happy Flow)
    User* user = new User(101, "Aditya", "Delhi");
    cout << "User: " << user->getName() << " is active." << endl;

    // User searches for restaurants by location
    vector<Restaurant*> restaurantList = Zomato->searchRestaurants("Delhi");

    if (restaurantList.empty()) {
        cout << "No restaurants found!" << endl;
        return 0;
    }
    cout << "Found Restaurants:" << endl;
    for (auto restaurant : restaurantList) {
        cout << " - " << restaurant->getName() << endl;
    }

    // User selects a restaurant
    Zomato->selectRestaurant(user, restaurantList[0]);

    cout << "Selected restaurant: " << restaurantList[0]->getName() << endl;

    // User adds items to the cart
    Zomato->addToCart(user, "P1");
    Zomato->addToCart(user, "P2");

    Zomato->printUserCart(user);

    // User checkout the cart
    Order* order = Zomato->checkoutNow(user, "Delivery", new UpiPaymentStrategy("1234567890"));
    
    // User pay for the cart. If payment is success, notification is sent.
    Zomato->payForOrder(user, order);

    // Cleanup Code.
    delete Zomato;
    delete user;
    
    return 0;
}