#include <iostream>
#include <string>



class Inventory{
private:
std::string pdt_ID;
std::string pdt_Name;
double pdt_Price;
int pdt_Quantity;

public:

//Master Constructor
Inventory(std::string item_ID, std::string item_Name, double item_Price, int item_Quantity){
    pdt_ID = item_ID;
    pdt_Name =  item_Name;
    pdt_Price = item_Price;
    pdt_Quantity = item_Quantity;
}

// Default Constructor (takes no arguments)
Inventory() : Inventory("unknown","unknown", 0.0, 0) {};

Inventory(std::string item_ID,std::string item_Name) : Inventory( item_ID, item_Name, 0.0, 0){}

void displayItem()const{
    std::cout << pdt_ID << "\t\t" << pdt_Name << "\t\t" << pdt_Price << "\t\t\t" << pdt_Quantity << std::endl;
}
    

};

void displayAll(const Inventory items[], int size){
    std::cout << "Product ID\tProduct Name\t\tUnit Price (GHS)\tQuantity" << std::endl;
    for(int i = 0; i < size ; i++){
        items[i].displayItem();
    }
}
int main(){

   

    Inventory inventory[]= {{"P001", "Rice (5kg)", 120.00, 15},
                            {"P002", "Cooking Oil (1L)", 45.00, 8}};

    //inventory[0].displayItem();

    displayAll(inventory, 2);


    return 0;
}