#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath> 

using namespace std;

// Helper: Normalizes input argument for case-insensitive matching 
string normalize_id(const string& s) {
    string result;
    for(char c : s) {
        if(c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
        if (c >= 'a' && c <= 'z' || c >= '0' && c <= '9' || c == '_') {
            result.push_back(c);
        }
    }
    return result;
}

// Item structure
struct Item {
    string id;
    string name;
    string description;
    bool usable = false;
    bool takeable = true; 
};

// Room structure
struct Room {
    string id;
    string name;
    string longDesc;
    string shortDesc;
    vector<string> items; 
    unordered_map<string,string> exits; 
    bool visited = false;
    bool dark = false; 
    string lockTarget = ""; 
    
    // COMBAT FIELDS
    string enemyId = ""; 
    int enemyHp = 0;
    int enemyDamage = 0;
};

// Player structure
struct Player {
    string location;
    int hp = 20;
    int maxHp = 20; 
    vector<string> inventory;
    bool lampIsLit = false; 
};

// Game class
class Game {
private:
    Player player;
    unordered_map<string, Room> rooms;
    unordered_map<string, Item> items;
    bool running = true;

    // DECLARATIONS (Functions with bodies defined later)
    void showBanner(); // NOW ONLY A DECLARATION
    void initWorld();
    void doHelp();
    void showRoom();
    void move(string dir);
    void attack();
    void use(string itemArg);

    // Helper functions
    string findItemInRoomByName(Room& r, const string& name_arg);
    string findItemInInventoryByName(const string& name_arg);
    void removeItemFromInventory(const string& itemId);
    bool hasItem(string itemId);

    // Implementation moved inside for simplicity (prevents linker issues)
    void take(string itemArg) {
        Room &r = rooms[player.location];
        
        string itemId = findItemInRoomByName(r, itemArg);

        if(!itemId.empty()) {
            if (!items[itemId].takeable) {
                cout << "You can't take that.\n";
                return;
            }
            player.inventory.push_back(itemId);
            
            r.items.erase(remove(r.items.begin(), r.items.end(), itemId), r.items.end());
            
            cout << "You picked up " << items[itemId].name << ".\n";
        } else {
            cout << "No such item here.\n";
        }
    }

    void showInventory() {
        if(player.inventory.empty()) cout << "Your inventory is empty.\n";
        else {
            cout << "Inventory:\n";
            for(auto &id : player.inventory) cout << "- " << items[id].name << "\n";
        }
    }

public:
    void run() {
        showBanner();
        initWorld();
        showRoom();

        string command;
        while(running) {
            cout << "\n> ";
            
            string line;
            if (!getline(cin, line)) break;
            
            string cmd, arg;
            size_t space = line.find(' ');
            
            if (space != string::npos) {
                cmd = line.substr(0, space);
                arg = line.substr(space + 1);
            } else {
                cmd = line;
                arg = "";
            }

            cmd = normalize_id(cmd);

            // Command Processing
            if(cmd == "look" || cmd == "l") showRoom();
            else if(cmd == "help" || cmd == "h") doHelp();
            else if(cmd == "go" || cmd == "g") move(arg);
            else if(cmd == "north" || cmd == "n") move("north");
            else if(cmd == "south" || cmd == "s") move("south");
            else if(cmd == "east" || cmd == "e") move("east");
            else if(cmd == "west" || cmd == "w") move("west");
            
            else if(cmd == "take" || cmd == "t") take(arg);
            else if(cmd == "use" || cmd == "u") use(arg);
            else if(cmd == "inventory" || cmd == "i") showInventory();
            else if(cmd == "attack") attack(); 
            else if(cmd == "quit" || cmd == "exit") {
                cout << "Thanks for playing! Goodbye!\n";
                running = false; 
            }
            else cout << "I don't understand that command. Type 'help' if you need guidance.\n";
        }
    }
};

// ---------------- IMPLEMENTATIONS OUTSIDE THE CLASS -----------------

// FIX: showBanner implementation added here
void Game::showBanner() {
    cout << R"(      
############################################
#                                          #
#      🌲 WELCOME TO FOREST ADVENTURE 🌲      #
#                                          #
#  Explore the forest, find treasures,    #
#   and defeat the skeleton guardian!     #
#                                          #
############################################
)" << "\n";
}

// Helper Implementations
string Game::findItemInRoomByName(Room& r, const string& name_arg) {
    string normalized_arg = normalize_id(name_arg);
    
    for (const string& id : r.items) {
        if (id.find(normalized_arg) != string::npos) return id;
        string normalized_name = normalize_id(items[id].name);
        if (normalized_name.find(normalized_arg) != string::npos) return id;
    }
    return "";
}

string Game::findItemInInventoryByName(const string& name_arg) {
    string normalized_arg = normalize_id(name_arg);
    
    for (const string& id : player.inventory) {
        if (id.find(normalized_arg) != string::npos) return id;
        string normalized_name = normalize_id(items[id].name);
        if (normalized_name.find(normalized_arg) != string::npos) return id;
    }
    return "";
}

void Game::removeItemFromInventory(const string& itemId) {
    player.inventory.erase(
        remove(player.inventory.begin(), player.inventory.end(), itemId),
        player.inventory.end());
}

bool Game::hasItem(string itemId) {
    return find(player.inventory.begin(), player.inventory.end(), itemId) != player.inventory.end();
}


// Core Logic Implementations

void Game::initWorld() {
    // Items
    items["lamp"] = {"lamp", "Oil Lamp", "Lights up dark areas.", true, true};
    items["rusty_key"] = {"rusty_key", "Rusty Key", "Opens locked chest.", true, true};
    items["potion"] = {"potion", "Health Potion", "Restores 10 HP.", true, true};
    items["sword"] = {"sword", "Sword", "Weapon to fight skeleton.", true, true};
    items["note"] = {"note", "Note", "A mysterious note.", false, true};
    items["fine_sword"] = {"fine_sword", "Fine Sword", "A sharper sword.", true, true}; 

    // Rooms
    rooms["clearing"] = {"clearing", "Forest Clearing",
                         "You are in a serene forest clearing. Paths lead north and east. Type 'help' if you are stuck!",
                         "You are back in the clearing.",
                         {"note"},
                         {{"north","dark_woods"}, {"east","cottage"}}, false, false, ""};

    rooms["cottage"] = {"cottage", "Small Cottage",
                        "You find a small cottage. A locked wooden chest sits here. You see a lamp and a rusty key.",
                        "You are at the cottage again. The chest is locked.",
                        {"lamp","rusty_key"},
                        {{"west","clearing"}}, false, false, "chest"}; 

    rooms["dark_woods"] = {"dark_woods", "Dark Woods",
                           "The woods are dark and creepy. You need a lamp to see properly.",
                           "The dark woods are still dark.",
                           {}, {{"south","clearing"},{"north","ruins"}}, false, true, ""}; 

    rooms["ruins"] = {"ruins", "Ancient Ruins",
                      "You reach ancient ruins. A skeleton guardian awaits!",
                      "You are at the ruins. Skeleton is here.",
                      {}, {{"south","dark_woods"}}, false, false, "", "skeleton", 15, 5}; 

    // Player start
    player.location = "clearing";
    player.maxHp = 20;
    player.hp = 20;
}

void Game::doHelp() {
    cout << "\n--- HELP ---\n";
    cout << "You interact with the world using simple verb-noun commands.\n";
    cout << "Available Commands:\n";
    cout << "  - ATTACK: Attacks the enemy in the room (if one exists).\n";
    cout << "  - LOOK (L), GO (N/S/E/W), TAKE (T), USE (U), INVENTORY (I), QUIT.\n";
    cout << "Goal: You must have the lamp and the sword to face the skeleton!\n";
    cout << "------------\n";
}

void Game::showRoom() {
    Room &r = rooms[player.location];
    cout << "\n========================================\n";
    
    if (r.dark && !player.lampIsLit) {
        cout << r.name << "\n";
        cout << "It is pitch black. You can't see anything but the exit back.\n";
    } else {
        if(!r.visited) { 
            cout << r.longDesc << "\n"; 
            r.visited = true; 
        } else {
            if (r.id == "cottage" && r.lockTarget.empty()) {
                cout << "You are at the cottage. The chest is now open.\n";
            } else {
                 cout << r.shortDesc << "\n";
            }
        }

        if(!r.items.empty()) {
            cout << "Items here:\n";
            for(auto &id : r.items) cout << "- " << items[id].name << "\n";
        }
        
        cout << "Exits:";
        for(auto &e : r.exits) cout << " " << e.first;
        
        if (r.id == "cottage" && !r.lockTarget.empty()) {
            cout << " (You can use the rusty_key to open chest)";
        }
        if (r.enemyHp > 0) {
            cout << " | ENEMY: " << r.enemyId << " (HP: " << r.enemyHp << ")";
        }
        cout << "\n";
    }

    cout << "HP: " << player.hp << "/" << player.maxHp << "\n";
    cout << "========================================\n";
}

void Game::move(string dir) {
    Room &r = rooms[player.location];
    string normalized_dir = normalize_id(dir);

    // 1. Check if the direction is valid at all
    if (!r.exits.count(normalized_dir)) {
        cout << "You can't go that way.\n";
        return;
    }
    
    string next_room_id = r.exits[normalized_dir];

    // Check if the destination room is Dark Woods
    if (next_room_id == "dark_woods") {
        if (rooms[next_room_id].dark && !player.lampIsLit) {
            cout << "The path is pitch black. You can't proceed without light.\n";
            return;
        }
    }
    
    // Check if the destination room is Ruins (The Lethal Zone Check)
    if (next_room_id == "ruins") {
        // Condition for instant death in Ruins: No lamp OR no sword (or both)
        if (!player.lampIsLit || !hasItem("fine_sword")) {
            cout << "You stumble into the ruins unprepared. The Skeleton Guardian senses your weakness and strikes you down instantly!\n";
            player.hp = 0;
            cout << "\n❌ You died instantly. Game Over.\n";
            running = false;
            return;
        }
    }

    // 4. Successful Move
    player.location = next_room_id;
    showRoom();
    
    // 5. Immediate Combat Encounter (if enemy is present)
    Room& next_r = rooms[player.location];
    if (next_r.enemyHp > 0) {
        cout << "\nATTENTION: A " << next_r.enemyId << " stands before you! You must ATTACK!\n";
    }
}

void Game::attack() {
    Room& r = rooms[player.location];

    if (r.enemyId.empty() || r.enemyHp <= 0) {
        cout << "There is no enemy here to attack.\n";
        return;
    }

    cout << "\n--- COMBAT ---\n";
    
    // Player's Turn
    int playerDamage = 0;
    if (hasItem("fine_sword")) {
        playerDamage = 5;
        cout << "You swing your Fine Sword and hit the " << r.enemyId << "!\n";
    
    }    // } else {
    //     playerDamage = 1;
    //     cout << "You punch the " << r.enemyId << " weakly.\n";
    // }

    r.enemyHp -= playerDamage;
    cout << "You deal " << playerDamage << " damage. " << r.enemyId << "'s HP is now " << max(0, r.enemyHp) << ".\n";

    // Check for Victory
    if (r.enemyHp <= 0) {
        cout << "\n💀 You defeated the " << r.enemyId << "! The ruins are now safe!\n";
        r.enemyHp = 0; 
        if (r.id == "ruins") {
            cout << "You have completed the Forest Adventure! Congratulations!\n";
            running = false;
        }
        return;
    }

    // Enemy's Turn (Only if enemy is still alive)
    int enemyDamage = r.enemyDamage;
    player.hp -= enemyDamage;
    cout << r.enemyId << " attacks you for " << enemyDamage << " damage! Your HP is now " << max(0, player.hp) << "/" << player.maxHp << ".\n";

    // Check for Defeat
    if (player.hp <= 0) {
        cout << "\n❌ You died fighting the " << r.enemyId << ". Game Over.\n";
        running = false;
    }
}

void Game::use(string itemArg) {
    string normalized_arg = normalize_id(itemArg);
    Room& r = rooms[player.location];

    // 1. SPECIAL ACTION (UNLOCKING)
    if (r.id == "cottage" && r.lockTarget == "chest" && normalized_arg.find("key") != string::npos) {
         if (hasItem("rusty_key")) {
            cout << "You use the Rusty Key to unlock the chest. It springs open!\n";
            rooms["cottage"].items.push_back("fine_sword"); 
            rooms["cottage"].items.push_back("potion");
            rooms["cottage"].lockTarget = ""; 
            showRoom();
            return;
        } else {
            cout << "The chest is locked. It looks like it needs a key.\n";
            return;
        }
    }

    // 2. CHECK INVENTORY for the item to USE
    string itemId = findItemInInventoryByName(itemArg);
    if(itemId.empty()) {
        cout << "You don't have that item.\n";
        return;
    }
    
    // 3. ITEM SPECIFIC USE logic
    if(itemId == "lamp") {
        player.lampIsLit = true;
        cout << "You light the Oil Lamp. You can now explore dark areas.\n";
    } else if(itemId == "potion") {
        player.hp = min(player.hp + 10, player.maxHp); 
        cout << "You drink the Health Potion. HP is now " << player.hp << "/" << player.maxHp << ".\n";
        removeItemFromInventory("potion"); 
    } else if(itemId == "fine_sword") { 
        cout << "You ready your Fine Sword. Use the 'attack' command to fight.\n";
    } else {
        cout << "You can't use the " << items[itemId].name << " here.\n";
    }
}

// Main function
int main() {
    Game game;
    game.run();
    return 0;
}