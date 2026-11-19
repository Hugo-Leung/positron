#include "GlobalSettings.hh"
Settings::Settings(){
    gunMode = 0;
}
Settings::~Settings()
{
}

Settings* const globalSettings = new Settings();
