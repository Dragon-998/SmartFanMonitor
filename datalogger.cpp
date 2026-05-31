#include "datalogger.h"
#include <QTextStream>
#include <QDateTime>

DataLogger::DataLogger() {}

bool DataLogger::open(const QString &fileName)
{
    file.setFileName(fileName);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text |QIODevice::Append)){
        return false;
    }
    QTextStream out(&file);
    out <<"time,temp,hum,fan,speed,mode\n";
    return true;
}

void DataLogger::save(const FanData &data)
{
    if(!file.isOpen()){
        return;
    }
    QTextStream out(&file);
    out << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")+ ","
        << QString::number(data.temp) + ","
        << QString::number(data.hum) + ","
        << data.fan + ","
        << QString::number(data.speed) + ","
        << data.mode + "\n";
}

void DataLogger::close()
{
    if(file.isOpen()){
        file.close();
    }
}

bool DataLogger::isOpen() const
{
    return file.isOpen();
}
