#include <iostream>
#include <vector>
#include <ctime>
#include <limits>
#include "SlayVibe.h"
// I don't use namespace std, not because I use ChatGPT, no, cuz I am that cool
/*class User {
    std::string username, password;
    int followers;
    int posts = rand()%100 + 1; // declared it seperately so every time someone visits others profile follower count or posts count won't change
    int likes = rand()%1001;
    bool streaming, isRegistered, hasRestriction;
    std::vector<User> visitors;
    std::vector<std::string> blockedList, followersList;
    static std::vector<std::string> usernames, defaultUsernames;
    void followedBy(const User& other) {
        for (const std::string& follower : followersList)
            if (follower == other.getUsername()) { std::cout<<"You already follow "<<username<<"!\n"; return; }
        followersList.push_back(other.getUsername()); std::cout<<"Followed successfully\n"; followers++;
    } // I implemented this frunctions in private so when I type zezva.follow(mzia) following this function
    void unfollowBy(const User& other) {
        for (int i = 0; i < followersList.size(); i++)
            if (followersList[i] == other.getUsername()) {
                followersList.erase(followersList.begin() + i);
                std::cout<<"Successfully unfollowed " << username << "!\n"; followers--;
            }
    } // mzia will be following zezva, but it would be better to have clean code so in public methods I reversed roles, it is zezva who follows mzia
    void visitedBy(const User& other) { visitors.push_back(other); }
    bool isValidPassword() { return password.length() > 5; } // Why not?
    bool isUsernameTaken() { for (const std::string& username : usernames) if (username == this->username) return true; return false; }
    bool isBlocked(const User& other) {
        for (const std::string& user : blockedList)
            if (user == other.getUsername()) return true;
        return false;
    } // It is here because who blocked who is confidential, one shouldn't have access to this
    bool isDefUsernameTaken() { for (const std::string& username : defaultUsernames) if (username == this->username) return true; return false; }
    void inputValidation(int& option) {
        while (!(std::cin >> option)) {
            std::cout << "[Error] Invalid input.\nPlease, note that input should be an integer 1 (if Yes) or 0 (if No).\nTry again: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
public:
    User() : username(defaultUsername()), password(""), followers(0), streaming(false), isRegistered(false), hasRestriction(false) { posts = 0; likes = 0; }
    User(const std::string& username, const std::string& password) : username(username), password(password), followers(0), hasRestriction(false), isRegistered(true) { usernames.push_back(username); }
    ~User(){}
    std::string defaultUsername() {
        long long num = rand()%10000000001; // The problem with this approach is that even tho chances are 1/10000000000 that
        if (isDefUsernameTaken()) defaultUsername(); // digit may reappear  for other user too, validation of this is  would be dull to implement
        defaultUsernames.push_back("user" + std::to_string(num)); // and I am lazy person, I hope this method works just fine
        return "user" + std::to_string(num); // In fact, I am so lazy I am not even gonna test it, I mean, who would? come on
    }
    std::string getUsername() const { return this->username; }
    std::vector<std::string> getFollowersList() const { return this->followersList; }
    void visit(User& other) {
        if (other.isBlocked(*this)) { std::cout<<"\nAccess Denied!\n"; return; }
        other.visitedBy(*this);
        other.print();
        int option;
        for (const std::string& follower : other.followersList)
            if (follower == username) {
                std::cout<<"Would you like to unfollow "<<other.getUsername()<<"? [Y:1/N:0]\n>";
                inputValidation(option);
                if (option == 1) { unfollow(other); }
                return;
            }
        std::cout<<"Would you like to follow "<<other.getUsername()<<"? [Y:1/N:0]\n>";
        inputValidation(option);
        if (option == 1) follow(other);
    }
    void block(const User& other) { if (!isBlocked(other)) blockedList.push_back(other.getUsername()); } // I mean, why not implement this
    void unblock(const User& other) {
        if (isBlocked(other)) {
            for (int i = 0; i < blockedList.size(); i++)
                if (other.getUsername() == blockedList[i]) blockedList.erase(blockedList.begin() + i);
        };
    } // If there is block there also has to be unblock
    void follow(User& other) const { other.followedBy(*this); }
    void unfollow(User& other) const { other.unfollowBy(*this); }
    // I don't really get the point of "setters" in this task, there is no point to have one, so why not implement "changeX" methods instead
    void changeUsername() {
        std::cout<<"==CHANGE USERNAME==\n";
        do {
            std::cout<<"Enter the new username: ";
            std::cin>>username;
            if (isUsernameTaken()) std::cout<<"[Error]Username is taken!\nTry again!\n";
        } while (isUsernameTaken());
        std::cout<<"Username changed successfully!\n";
    }
    void changePassword() {
        std::cout<<"==CHANGE PASSWORD==\n";
        std::string oldPassword = password;
        do {
            std::cout<<"Enter the new password: ";
            std::cin>>password;
            if (oldPassword == password) std::cout<<"[Error] You cannot set the same password!\nTry again!\n";
            if (!isValidPassword()) std::cout<<"[Error] Password has to be greater than 5 characters!\nTry again!\n";
        } while (!isValidPassword() || oldPassword == password);
        std::cout<<"Successfully changed the password!\n";
    }
    void setFollowers(const int& followers) { this->followers = followers; }
    void seeVisitors() const {
        std::cout<<"Visitors:\n";
        int it = 0;
        for (const auto& user : visitors)
            std::cout<<'\t'<<++it<<". "<<user.getUsername()<<std::endl;
    }
    void registration() {
        if (!isRegistered) {
            std::cout<<"===REGISTER!===\n";
            do {
                std::cout<<"Enter the Username: ";
                std::cin>>username;
                if (isUsernameTaken()) std::cout<<"[Error]Username is taken!\nTry again!\n";
            } while (isUsernameTaken());
            usernames.push_back(username);
            do {
                std::cout<<"Enter the Password: ";
                std::cin>>password;
                if (!isValidPassword()) std::cout<<"[Error]Password is too short!\nTry Again!\n";
            } while (!isValidPassword());
            std::cout<<"===============\n";
        }
        else {
            std::cout<<"User "<<username<<" is registered already!\n";
        }
    }
    void goLive() {
        // Like how on earth I should use percentage of followers if default value is 0? One approach is to give user who starts the live +100 followers in this function
        // The other is to create accounts that was already existing with followers, but then I will have to implement setFollowers, and task also asks for setters so I think it would be valid to add such method
        if (hasRestriction){ std::cout<<"[Error] "<<username<<" has restriction to go to live!\n"; return; }
        if (streaming) { std::cout<<"[Error] unable to start live "<<username<<" is in live already!\n"; return; }
        streaming = true;
        int increaseViews = rand()%2;
        if (increaseViews == 1) followers += followers*(rand() % 36+5)/100;
        else {
            int num = rand()%31;
            if (num <= 25) followers -= (num)*followers/100;
            else {
                followers -= (num)*followers/100;
                std::cout<<"[Warning] "<<username<<" got restricted for violating app rules!\n";
                hasRestriction = true; streaming = false;
            }
        }
    }
    void stalk(User& other) {
        if (!isRegistered) other.print();
        else {if (!isBlocked(other)) this->visit(other);} // Gotta catch sneaky users who tryna stalk with accounts signed in
    }
    void print() {
        std::cout<<"============\n";
        std::cout<<"Username: @"<< this->username <<std::endl;
        std::cout<<"Followers: "<< this->followers <<std::endl;
        std::cout<<"Visitors: "<< visitors.size() <<std::endl;
        std::cout<<"Posts: "<< posts;
        std::cout<<"| Likes: "<< likes <<std::endl;
        std::cout<<"============\n";
    }
};*/
std::vector<std::string> User::usernames, User::defaultUsernames;
int main() {
    srand(time(NULL));
    // This is elite level storytelling
    User aurelianoBuendia("elColonel", "remediosForever");
    User remediosMoscote("remediosYoung", "angelOfMacondo");
    User aurelianoBuendiaSpam;
    aurelianoBuendiaSpam.print();
    aurelianoBuendia.print();
    remediosMoscote.print();
    /*// Stalk-block-visit testing
    aurelianoBuendiaSpam.stalk(remediosMoscote);
    aurelianoBuendiaSpam.stalk(remediosMoscote);
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.block(aurelianoBuendia);
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.unblock(aurelianoBuendia);
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.seeVisitors();*/

    /*// Testing goLive
    remediosMoscote.setFollowers(100);
    remediosMoscote.goLive();
    remediosMoscote.print();
    remediosMoscote.goLive();*/

    /*// Registrasion testing
    User melquiades;
    User joseArcadio("JoseArcadio","macondo123");
    melquiades.registration();
    joseArcadio.changePassword();*/
    return 0;
}