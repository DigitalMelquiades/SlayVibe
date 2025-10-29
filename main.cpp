#include <iostream>
#include <vector>
#include <ctime>
#include <limits>
#include "SlayVibe.h"
// I don't use namespace std, not because I use ChatGPT, no, cuz I am that cool
std::vector<std::string> User::usernames, User::defaultUsernames;
int main() {
    srand(time(NULL));
    // This is elite level storytelling, writing this code like parchments which foresee end of race condemned for one hundred years of solitude.
    User aurelianoBuendia("elColonel", "remediosForever");
    User remediosMoscote("remediosYoung", "angelOfMacondo");
    User aurelianoBuendiaSpam;
    aurelianoBuendiaSpam.print();
    aurelianoBuendia.print();
    remediosMoscote.print();

    // Stalk-block-visit testing
    aurelianoBuendiaSpam.stalk(remediosMoscote);
    aurelianoBuendiaSpam.stalk(remediosMoscote); // Called it multiple times to prove that visitors don't increase
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.block(aurelianoBuendia);
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.unblock(aurelianoBuendia);
    aurelianoBuendia.visit(remediosMoscote);
    remediosMoscote.seeVisitors();

    // Testing goLive
    remediosMoscote.setFollowers(100);
    remediosMoscote.goLive();
    remediosMoscote.print();
    remediosMoscote.goLive();
    // Because we have "streaming" value user cannot go to live when he is already in live

    // Registrasion testing
    User melquiades;
    User joseArcadio("JoseArcadio","macondo123");
    melquiades.registration();
    joseArcadio.changePassword();
    //joseArcadio.changeUsername();
    return 0;
}
// GitHub repository for this project: "https://github.com/DigitalMelquiades/SlayVibe"