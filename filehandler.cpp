#include "FileHandler.h"
#include <fstream>
#include <iostream>


#include "BakeryItems.h"
#include "Beverages.h"
#include "DairyProducts.h"
#include "DryPantryGoods.h"
#include "FreshProduce.h"
#include "FrozenFoods.h"
#include "MeatPoultry.h"

FileHandler::FileHandler(const string& file) : filename(file) {}

void FileHandler::save(const Vector<product*>& products) {
    json j_array = json::array(); 
    
    for (int i = 0; i < products.getSize(); ++i) {
        product* p = products.get(i);
        json item = p->tojson(); 
        
        if (dynamic_cast<BakeryItems*>(p)) 
            item["category"] = "Bakery";
        else if (dynamic_cast<Beverages*>(p)) 
            item["category"] = "Beverage";
        else if (dynamic_cast<dairyProducts*>(p)) 
            item["category"] = "Dairy";
        else if (dynamic_cast<DryPantryGoods*>(p)) 
            item["category"] = "DryPantry";
        else if (dynamic_cast<freshProduce*>(p)) 
            item["category"] = "Fresh";
        else if (dynamic_cast<FrozenFoods*>(p)) 
            item["category"] = "Frozen";
        else if (dynamic_cast<MeatPoultry*>(p)) 
            item["category"] = "Meat";
        else 
            item["category"] = "Generic";
        
        j_array.push_back(item);
    }
    
    ofstream ofs(filename);
    if (ofs.is_open()) {
        ofs << j_array.dump(4); // Indent 4 spaces
        ofs.close();
        cout << "Catalog saved to " << filename << endl;
    }
}

Vector<product*> FileHandler::load() {
    Vector<product*> loaded_products;
    ifstream ifs(filename);
    
    if (!ifs.is_open()) {
        cout << "No save file detected. Catalog is empty." << endl;
        return loaded_products; 
    }
    
    json j_array = json::parse(ifs);
    ifs.close();
    
    for (const auto& item : j_array) {
        string cat = item.at("category").get<string>();
        
        // Rebuild instructions mapping
        if (cat == "Bakery") 
            loaded_products.push_back(new BakeryItems(BakeryItems::fromjson(const_cast<json&>(item))));
        else if (cat == "Beverage") 
            loaded_products.push_back(new Beverages(Beverages::fromjson(const_cast<json&>(item))));
        else if (cat == "Dairy") 
            loaded_products.push_back(new dairyProducts(dairyProducts::fromjson(item)));
        else if (cat == "DryPantry") 
            loaded_products.push_back(new DryPantryGoods(DryPantryGoods::fromjson(const_cast<json&>(item))));
        else if (cat == "Fresh") 
            loaded_products.push_back(new freshProduce(freshProduce::fromjson(const_cast<json&>(item))));
        else if (cat == "Frozen") 
            loaded_products.push_back(new FrozenFoods(FrozenFoods::fromjson(const_cast<json&>(item))));
        else if (cat == "Meat") 
            loaded_products.push_back(new MeatPoultry(MeatPoultry::fromjson(const_cast<json&>(item))));
        else 
            loaded_products.push_back(new product(product::fromjson(item)));
    }
    
    cout << "Successfully loaded " << loaded_products.getSize() << " products!" << endl;
    return loaded_products;
}