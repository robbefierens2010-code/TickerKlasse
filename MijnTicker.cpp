
#include "MijnTicker.h"

// Constructor
MijnTicker::MijnTicker(unsigned long delay, unsigned long startDelay)
    : _delay(delay),
      _startDelay(startDelay),
      _startTijd(0),
      _laatsteUitvoering(0),
      _gestart(false),
      _eersteUitvoering(true),
      _callback(nullptr)
{
}

// Callback registreren
void MijnTicker::attach(void (*callback)()) {

    // Het adres van de callbackfunctie bewaren
    _callback = callback;

    // Timer opnieuw laten starten
    _gestart = false;
    _eersteUitvoering = true;
}

// Callback uitschakelen
void MijnTicker::detach() {

    // Callback verwijderen
    _callback = nullptr;

    // Timer terugzetten
    _gestart = false;
    _eersteUitvoering = true;
}

// Gewone delay aanpassen
void MijnTicker::setDelay(unsigned long delay) {

    // Nieuwe wachttijd opslaan
    _delay = delay;
}

// Timer controleren
void MijnTicker::handle(unsigned long huidigeTijd) {

    // Zonder callback gebeurt er niets
    if (_callback == nullptr) {
        return;
    }

    // Timer starten bij de eerste oproep na attach()
    if (!_gestart) {
        _startTijd = huidigeTijd;
        _gestart = true;
    }

    // Eerste callback: opstartvertraging controleren
    if (_eersteUitvoering) {

        if (huidigeTijd - _startTijd >= _startDelay) {

            _eersteUitvoering = false;
            _laatsteUitvoering = huidigeTijd;

            // Callback uitvoeren
            _callback();
        }
    }

    // Volgende callbacks: gewone delay controleren
    else if (huidigeTijd - _laatsteUitvoering >= _delay) {

        _laatsteUitvoering = huidigeTijd;

        // Callback uitvoeren
        _callback();
    }
}
