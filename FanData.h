#ifndef FANDATA_H
#define FANDATA_H

#include <QString>
struct FanData
{
    double temp = 0;
    double hum = 0;
    QString fan = "ON";
    int speed = 0;
    QString mode = "AUTO";
};

#endif // FANDATA_H
