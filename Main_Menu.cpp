#include <iostream>
#include "Leah Kusah/Login.h"
#include "Leah Kusah/Footballleague.h"
#include "Menu.h"
using namespace std;

int main() {
    Login login("admin", "add123");
    if (!login.authenticate()) {
        return 0;
    }

    FootballLeague league("Kingston Premier Football League", 2026);
    league.loadAllData();

    Menu menu(league);
    menu.run();

    return 0;
}