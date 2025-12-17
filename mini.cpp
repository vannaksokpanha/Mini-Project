#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
using namespace std;

// Person class
class Person {
public:
    int id;
    string name;
    vector<string> hobbies;
    
    Person() {}
    Person(int i, string n, vector<string> h = {}) : id(i), name(n), hobbies(h) {}
};

// Social Network class
class SocialNetwork {
private:
    map<int, Person> people;
    map<int, vector<int>> friendsList;
    
    // Check if two people are friends
    bool areFriends(int p1, int p2) {
        if (!friendsList.count(p1)) return false;
        for (int friendId : friendsList[p1]) {
            if (friendId == p2) return true;
        }
        return false;
    }
    
    // Calculate interest match percentage
    float interestMatch(int p1, int p2) {
        if (!people.count(p1) || !people.count(p2)) return 0;
        
        int common = 0;
        for (string hobby1 : people[p1].hobbies) {
            for (string hobby2 : people[p2].hobbies) {
                if (hobby1 == hobby2) common++;
            }
        }
        
        if (people[p1].hobbies.size() > 0) {
            return (float)common / people[p1].hobbies.size();
        }
        return 0;
    }

public:
    // Add new person
    void addPerson(int id, string name, vector<string> hobbies = {}) {
        people[id] = Person(id, name, hobbies);
        friendsList[id] = {};
        cout << "Added: " << name << endl;
    }
    
    // Add friendship
    void makeFriends(int p1, int p2) {
        if (p1 == p2) {
            cout << "Cannot add self as friend" << endl;
            return;
        }
        
        if (areFriends(p1, p2)) {
            cout << people[p1].name << " and " << people[p2].name << " are already friends" << endl;
            return;
        }
        
        friendsList[p1].push_back(p2);
        friendsList[p2].push_back(p1);
        cout << people[p1].name << " and " << people[p2].name << " are now friends" << endl;
    }
    
    // Friend suggestion feature
    void suggestFriends(int userId) {
        if (!people.count(userId)) {
            cout << "User not found" << endl;
            return;
        }
        
        cout << endl << "Friend suggestions for " << people[userId].name << ":" << endl;
        cout << "----------------------------------------" << endl;
        
        map<int, float> suggestions;
        
        // Look at friends of friends
        for (int friendId : friendsList[userId]) {
            for (int friendOfFriend : friendsList[friendId]) {
                if (friendOfFriend == userId) continue;
                if (areFriends(userId, friendOfFriend)) continue;
                
                float score = 0;
                
                // Count mutual friends
                int mutual = 0;
                for (int myFriend : friendsList[userId]) {
                    if (areFriends(myFriend, friendOfFriend)) {
                        mutual++;
                    }
                }
                score += mutual * 10;
                
                // Add interest matching
                score += interestMatch(userId, friendOfFriend) * 5;
                
                suggestions[friendOfFriend] = score;
            }
        }
        
        // Sort and display suggestions
        vector<pair<int, float>> result(suggestions.begin(), suggestions.end());
        sort(result.begin(), result.end(), 
             [](pair<int,float> a, pair<int,float> b) { return a.second > b.second; });
        
        if (result.empty()) {
            cout << "No suggestions available" << endl;
            return;
        }
        
        int rank = 1;
        for (auto& sug : result) {
            Person p = people[sug.first];
            cout << rank << ". " << p.name;
            cout << " | Common interests: ";
            for (string h : p.hobbies) cout << h << " ";
            cout << "| Score: " << sug.second << "/100" << endl;
            rank++;
        }
    }
    
    // Show connection between two people
    void showConnection(int p1, int p2) {
        if (!people.count(p1) || !people.count(p2)) {
            cout << "One or both users not found" << endl;
            return;
        }
        
        if (p1 == p2) {
            cout << "Same person" << endl;
            return;
        }
        
        cout << endl << "Finding connection between " << people[p1].name 
             << " and " << people[p2].name << ":" << endl;
        
        if (areFriends(p1, p2)) {
            cout << people[p1].name << " and " << people[p2].name 
                 << " are direct friends" << endl;
            return;
        }
        
        // Check for 2-step connection
        for (int friend1 : friendsList[p1]) {
            if (areFriends(friend1, p2)) {
                cout << people[p1].name << " -> " << people[friend1].name 
                     << " -> " << people[p2].name << endl;
                cout << "They are connected through 1 mutual friend" << endl;
                return;
            }
        }
        
        // Check for 3-step connection
        for (int friend1 : friendsList[p1]) {
            for (int friend2 : friendsList[friend1]) {
                if (areFriends(friend2, p2)) {
                    cout << people[p1].name << " -> " << people[friend1].name 
                         << " -> " << people[friend2].name 
                         << " -> " << people[p2].name << endl;
                    cout << "They are connected through 2 mutual friends" << endl;
                    return;
                }
            }
        }
        
        cout << "No connection found within 3 steps" << endl;
    }
    
    // Display person's profile
    void displayProfile(int id) {
        if (!people.count(id)) {
            cout << "Profile not found" << endl;
            return;
        }
        
        Person p = people[id];
        cout << endl << "PROFILE: " << p.name << endl;
        cout << "Interests: ";
        for (string h : p.hobbies) cout << h << " ";
        cout << endl;
        
        cout << "Friends: ";
        if (friendsList[id].empty()) {
            cout << "None";
        } else {
            for (int friendId : friendsList[id]) {
                cout << people[friendId].name << " ";
            }
        }
        cout << endl;
    }
};

int main() {
    SocialNetwork network;
    
    cout << "=== Social Network Friend Recommendation ===" << endl;
    cout << endl;
    
    // Add people with interests
    network.addPerson(1, "Alice", {"Music", "Travel", "Photography"});
    network.addPerson(2, "Bob", {"Sports", "Gaming", "Music"});
    network.addPerson(3, "Charlie", {"Tech", "Photography", "Reading"});
    network.addPerson(4, "Diana", {"Music", "Travel", "Dancing"});
    network.addPerson(5, "Eve", {"Sports", "Cooking"});
    
    cout << endl << "Creating friendships..." << endl;
    cout << "----------------------------" << endl;
    
    // Create friendships
    network.makeFriends(1, 2);  // Alice - Bob
    network.makeFriends(1, 3);  // Alice - Charlie
    network.makeFriends(2, 3);  // Bob - Charlie
    network.makeFriends(2, 5);  // Bob - Eve
    network.makeFriends(3, 4);  // Charlie - Diana
    
    cout << endl;
    
    // Show Alice's profile
    network.displayProfile(1);
    
    // Get friend suggestions for Alice
    network.suggestFriends(1);
    
    // Show connections
    network.showConnection(1, 4);  // Alice to Diana
    network.showConnection(1, 5);  // Alice to Eve
    
    cout << endl << "=== How the system works ===" << endl;
    cout << "1. Looks at friends of your friends" << endl;
    cout << "2. Checks for mutual friends" << endl;
    cout << "3. Considers shared interests" << endl;
    cout << "4. Suggests people with highest scores" << endl;
    
    return 0;
}