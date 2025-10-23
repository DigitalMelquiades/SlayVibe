#include <iostream>
#include <vector>
#include <ctime>
#include <limits>
// I don't use namespace std, not because I use ChatGPT, no, cuz I am that cool
class User {
    std::string username, password;
    int followers;
    bool streaming, isRegistered, hasRestriction;
    std::vector<User> visitors;
    std::vector<std::string> blockedList, followersList;
    void followedBy(const User& other) {
        for (const std::string& follower : followersList)
            if (follower == other.getUsername()) { std::cout<<"You already follow "<<username<<"!\n"; return; }
        followersList.push_back(other.getUsername()); std::cout<<"Followed successfully\n"; followers++;
    }
    void unfollowBy(const User& other) {
        for (int i = 0; i < followersList.size(); i++)
            if (followersList[i] == other.getUsername()) {
                followersList.erase(followersList.begin() + i);
                std::cout<<"Unfollowed " << username << " successfully!\n"; followers--;
            }
    }
    void visitedBy(const User& other) { visitors.push_back(other); }
public:
    User() : username(defaultUsername()), password(""), followers(0), streaming(false), isRegistered(false), hasRestriction(false) {}
    User(std::string username, std::string password) : username(username), password(password), followers(0), hasRestriction(false) {}
    ~User(){}
    std::string defaultUsername() {
        long long num = rand()%10000000001; // The problem with this approach is that even tho chances are 1/10000000000 that
        return "user" + std::to_string(num); // digit may reappear  for oser user too, validation of this is  would be dull to implement, and I am lazy person
    }
    std::string getUsername() const { return this->username; }
    std::vector<std::string> getFollowersList() const { return this->followersList; }
    void visit(User& other) {
        if (other.isBlocked(*this)) { std::cout<<"\nAccess Denied!\n"; return; }
        other.visitedBy(*this);
        other.print();
        int option;
        std::cout<<"Would you like to follow "<<other.getUsername()<<"? [Y:1/N:0]\n>";
        while (!(std::cin >> option)) {
            std::cout << "[Error] Invalid input.\nPlease, note that input should be an integer 1 (if Yes) or 0 (if No).\nTry again: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        option == 1 ? follow(other) : unfollow(other);
    }
    void block(const User& other) { if (!isBlocked(other)) blockedList.push_back(other.getUsername()); }
    void unblock(const User& other) {
        if (isBlocked(other)) {
            for (int i = 0; i < blockedList.size(); i++)
                if (other.getUsername() == blockedList[i]) blockedList.erase(blockedList.begin() + i);
        };
    }
    bool isBlocked(const User& other) {
        for (const std::string& user : blockedList)
            if (user == other.getUsername()) return true;
        return false;
    }
    void follow(User& other) const { other.followedBy(*this); }
    void unfollow(User& other) const { other.unfollowBy(*this); }
    void seeVisitors() const {
        std::cout<<"Visitors:\n";
        int it = 0;
        for (const auto& user : visitors)
            std::cout<<'\t'<<++it<<". "<<user.getUsername()<<std::endl;
    }
    void goLive() {}
    void print() {
        std::cout<<"============\n";
        std::cout<<"Username: "<<this->username<<std::endl;
        std::cout<<"Followers: "<<this->followers<<std::endl;
        std::cout<<"Visitors: "<<visitors.size()<<std::endl;
        std::cout<<"============\n";
    }
};

int main() {
    srand(time(NULL));
    User aurelianoBuendia("elColonel", "remediosForever");
    User remediosMoscote("remediosYoung", "angelOfMacondo");
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.block(aurelianoBuendia);
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.unblock(aurelianoBuendia);
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.seeVisitors();
    return 0;
}