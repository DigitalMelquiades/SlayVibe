//
// Created by DigitalMelquiades on 10/26/25.
//

#ifndef SLAYVIBE_SLAYVIBE_H
#define SLAYVIBE_SLAYVIBE_H
#include <iostream>
#include <vector>
class User {
    std::string username, password;
    int followers;
    int posts = rand()%100 + 1;
    int likes = rand()%1001;
    bool streaming, isRegistered, hasRestriction;
    std::vector<User> visitors;
    std::vector<std::string> blockedList, followersList;
    static std::vector<std::string> usernames, defaultUsernames;
    void followedBy(const User& other);
    void unfollowBy(const User& other);
    void visitedBy(const User& other);
    bool isValidPassword();
    bool isUsernameTaken();
    bool isBlocked(const User& other);
    bool isDefUsernameTaken();
    void inputValidation(int& option);
public:
    User();
    User(const std::string& username, const std::string& password);
    ~User();
    std::string defaultUsername();
    std::string getUsername() const;
    std::vector<std::string> getFollowersList() const;
    void visit(User& other);
    void block(const User& other);
    void unblock(const User& other);
    void follow(User& other) const;
    void unfollow(User& other) const;
    void changeUsername();
    void changePassword();
    void setFollowers(const int& followers);
    void seeVisitors() const;
    void registration();
    void goLive();
    void stalk(User& other);
    void print();
};

#endif //SLAYVIBE_SLAYVIBE_H