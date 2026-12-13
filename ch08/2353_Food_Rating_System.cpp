#include "../common/HeapPrioritQueue_w_VectorTree.hpp"
#include <iostream>
#include <math.h>
#include <memory>
#include <unordered_map>
#include <vector>

using namespace std;

class FoodRatings {

private:
    struct food_entry {
        string food;
        string cuisine;
        int rating;
    };

    class isMore {
    public:
        bool operator()(const FoodRatings::food_entry* a,
            const FoodRatings::food_entry* b)
        {
            if (a->cuisine != b->cuisine) {
                throw invalid_argument("cuisines should match");
            }
            if (a->rating == b->rating) {
                return a->food < b->food;
            }
            return a->rating > b->rating;
        }
    };

    unordered_map<string, food_entry*> food_entry_map;
    unordered_map<string, HeapPriorityQueue<food_entry*, isMore>> cuisine_entry_map;

public:
    FoodRatings(vector<string>& foods,
        vector<string>& cuisines,
        vector<int>& ratings)
        : cuisine_entry_map()
    {
        int len = static_cast<int>(foods.size());
        for (int i = 0; i < len; i++) {
            auto it = cuisine_entry_map.find(cuisines[i]);
            if (it == cuisine_entry_map.end()) {
                it = cuisine_entry_map.emplace(cuisines[i],
                                          HeapPriorityQueue<food_entry*, isMore> {})
                         .first;
            }
            food_entry* new_food_entry = new food_entry { foods[i], cuisines[i], ratings[i] };
            it->second.insert(new_food_entry);
            // maintain a map for food - cuisine mapping for replace calling later
            auto it2 = food_entry_map.find(foods[i]);
            if (it2 == food_entry_map.end()) {
                food_entry_map.emplace(foods[i], new_food_entry);
            }
        }
    }

    void changeRating(string food, int newRating)
    {
        food_entry* entry_ptr = food_entry_map[food];
        entry_ptr->rating = newRating;
        HeapPriorityQueue<food_entry*, isMore>::Position pos
            = cuisine_entry_map[entry_ptr->cuisine].find(entry_ptr);
        cuisine_entry_map[entry_ptr->cuisine].reorder(pos);
        // food_entry_map[food] = cuisine_entry_map[(*pos)->cuisine].reorderWNewPos(pos);
    }

    string highestRated(string cuisine)
    {
        return cuisine_entry_map[cuisine].min()->food;
    }
};

/**
 * Your FoodRatings object will be instantiated and called as such:
 * FoodRatings* obj = new FoodRatings(foods, cuisines, ratings);
 * obj->changeRating(food,newRating);
 * string param_2 = obj->highestRated(cuisine);
 */

int main()
{
    vector<string> foods { "kimchi", "miso", "sushi", "moussaka", "ramen", "bulgogi" };
    vector<string> cuisines { "korean", "japanese", "japanese", "greek", "japanese", "korean" };
    vector<int> ratings { 9, 12, 8, 15, 14, 7 };
    FoodRatings FoodRatingsObj(foods, cuisines, ratings);
    cout << FoodRatingsObj.highestRated("korean") << endl;
    cout << FoodRatingsObj.highestRated("japanese") << endl;
    FoodRatingsObj.changeRating("sushi", 16);
    cout << FoodRatingsObj.highestRated("japanese") << endl;
    FoodRatingsObj.changeRating("ramen", 16);
    cout << FoodRatingsObj.highestRated("japanese") << endl;

    return 0;
}