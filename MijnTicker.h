
#ifndef MIJNTICKER_H
#define MIJNTICKER_H

class MijnTicker {

private:
    unsigned long _delay;             // Wachttijd tussen callbacks
    unsigned long _startDelay;        // Wachttijd voor de eerste callback

    unsigned long _startTijd;         // Tijdstip waarop de timer start
    unsigned long _laatsteUitvoering; // Tijdstip van de vorige callback

    bool _gestart;                    // Is de timer gestart?
    bool _eersteUitvoering;           // Moet de eerste callback nog gebeuren?

    // Functiepointer die het adres van de callback bewaart
    void (*_callback)();

public:
    // Constructor: gewone delay en optionele opstartvertraging
    MijnTicker(unsigned long delay, unsigned long startDelay = 0);

    // Callback registreren
    void attach(void (*callback)());

    // Callback verwijderen
    void detach();

    // De gewone delay aanpassen
    void setDelay(unsigned long delay);

    // Controleren of de callback uitgevoerd moet worden
    void handle(unsigned long huidigeTijd);
};

#endif
