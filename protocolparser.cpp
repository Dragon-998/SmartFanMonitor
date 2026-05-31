#include "protocolparser.h"
#include <QStringList>

protocolParser::protocolParser() {}

//解析FanData的结构
bool protocolParser::parse(QString line, FanData &fanData)
{
    QStringList parts = line.split(',');
    bool hasTemp = false;
    bool hasFan = false;
    for(QString part : parts){
        QStringList kv = part.split(':');
        if(kv.size()%2!=0){
            continue;
        }
        QString key = kv[0].trimmed().toUpper();
        QString value = kv[1].trimmed();
        if(key == "TEMP"){
            hasTemp = true;
            fanData.temp = value.toDouble();
        }else if(key == "HUM"){
            fanData.hum = value.toDouble();
        }else if(key == "FAN"){
            hasFan = true;
            fanData.fan = value;
        }else if(key == "SPEED"){
            fanData.speed = value.toUInt();
        }else if(key == "MODE"){
            fanData.mode = value;
        }
    }
    return hasFan && hasTemp;
}
