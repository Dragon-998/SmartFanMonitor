#ifndef SERIALMANAGER_H
#define SERIALMANAGER_H

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>

class SerialManager : public QObject
{
    Q_OBJECT
public:
    explicit SerialManager(QObject *parent = nullptr);
    QStringList getAvailablePorts();
    bool openSerial(const QString &portName,int baudRate);
    void closeSerial();
    bool isOpen() const;
    void sendCommand(QString com);

private:
    QSerialPort *serialPort;
    QByteArray arr;

signals:
    void lineReceived(QString line);
    void errorOccurred(QString error);

private slots:
    void readData();
};

#endif // SERIALMANAGER_H
