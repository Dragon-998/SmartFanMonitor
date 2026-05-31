#ifndef DATALOGGER_H
#define DATALOGGER_H

#include "FanData.h"
#include <QFile>
#include <QString>

class DataLogger
{
public:
    DataLogger();
    bool open(const QString &fileName);
    void save(const FanData &data);
    void close();
    bool isOpen() const;

private:
    QFile file;
};

#endif // DATALOGGER_H
