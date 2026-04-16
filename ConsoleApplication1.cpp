#include <iostream>
#include "clsLoginScreen.h"

using namespace std;

/*void PrintCurrencyCard(clsCurrency Currency)
{
    cout << "\nCurrency Card:";
    cout << "\n----------------";
    cout << "\nCountry : " << Currency.Country();
    cout << "\nCode    : " << Currency.CurrencyCode();
    cout << "\nName    : " << Currency.CurrencyName();
    cout << "\nRate(1$): " << Currency.Rate();
    cout << "\n----------------";
}*/

int main()
{
    while (true)
    {
        if (!clsLoginScreen::ShowLoginScreen())
        {
            break;
        }
    }
    
    return 0;
}