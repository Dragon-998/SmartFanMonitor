#ifndef PROTOCOLPARSER_H
#define PROTOCOLPARSER_H

#include "FanData.h"
#include <QString>


class protocolParser
{
public:
    protocolParser();
    static bool parse(QString line,FanData &fanData);
};

#endif // PROTOCOLPARSER_H
