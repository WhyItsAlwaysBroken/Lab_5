#include <iostream>
#include "taxi.h"

int main() {
    TaxiCentralDispatcher yandex;
    Driver ashot("Ashot Bileberiebievish", "Lada Priora", 4.6, yandex);
    Driver kenkarsin("Ken Karsin", "Hyundai Solaris", 4.77, yandex);
    yandex.registerDriver(ashot);
    yandex.registerDriver(kenkarsin);
    Passenger anna("Anna Marieva", yandex);
    Passenger oleg("Oleg Ivanov", yandex);
    Passenger petr("Petr Perviy", yandex);
    anna.callTaxi("Univermag");
    oleg.callTaxi("School");
    petr.callTaxi("Aeroport");
    kenkarsin.finishOrder();
    ashot.finishOrder();
    kenkarsin.finishOrder();
    return 0;
}