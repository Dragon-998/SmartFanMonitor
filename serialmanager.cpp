#include "serialmanager.h"
#include <QList>

SerialManager::SerialManager(QObject *parent)
    : QObject{parent}
{
    serialPort = new QSerialPort(this);
    connect(serialPort,&QSerialPort::readyRead,this,&SerialManager::readData);
}

//获取端口号
QStringList SerialManager::getAvailablePorts()
{
    QStringList serialPortName;
    QList<QSerialPortInfo> serialInfos = QSerialPortInfo::availablePorts();
    for(const QSerialPortInfo &info : serialInfos){
        serialPortName.append(info.portName());
    }
    return serialPortName;
}

//打开端口
bool SerialManager::openSerial(const QString &portName, int baudRate)
{
    serialPort->setPortName(portName);
    serialPort->setBaudRate(baudRate);
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);
    serialPort->setFlowControl(QSerialPort::NoFlowControl);
    if(!serialPort->open(QIODevice::ReadWrite)){
        emit errorOccurred(serialPort->errorString());
        return false;
    }
    return true;
}

//关闭端口
void SerialManager::closeSerial()
{
    if(serialPort->isOpen()){
        serialPort->close();
    }
}

//判断端口是否打开
bool SerialManager::isOpen() const
{
    return serialPort->isOpen();
}

//给stm32发送数据
void SerialManager::sendCommand(QString com)
{
    if(!serialPort->isOpen()){
        return;
    }
    QByteArray arr = (com+"\r\n").toUtf8();
    serialPort->write(arr);
}

//读取数据
void SerialManager::readData()
{
    arr += serialPort->readAll();
    while(arr.contains("\n")){
        int index = arr.indexOf('\n');
        QByteArray oneLine = arr.left(index);
        arr.remove(0,index+1);
        QString msg = QString::fromUtf8(oneLine).trimmed();
        if(!msg.isEmpty()){
            emit lineReceived(msg);
        }
    }
}
