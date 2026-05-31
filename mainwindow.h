#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "FanData.h"
#include "serialmanager.h"
#include "chartmanager.h"
#include "datalogger.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void scanPorts();
    void openOrCloseSerial();
    void handleSerialLine(QString line);
    void handleSerialError(QString error);
    void updateDeviceUi(const FanData &data);
    void checkAlarm(const FanData &data);

public slots:
    void setAutoMode();
    void setManualMode();
    void fanOn();
    void fanOff();
    void setSpeed();
    void setTempThreshold();
    void startSaveCsv();
    void stopSaveCsv();
    void clearLog();
    void clearChart();
    void exportLog();
    void updateTempStats(double temp);

private:
    void initUi();
    void showRawData(QString line);

private:
    Ui::MainWindow *ui;
    SerialManager *serialManager;
    ChartManager *chartManager;
    double alarmTemp = 38.0;
    DataLogger logger;
    double maxTemp = -1000;
    double minTemp = 1000;
    double sumTemp = 0;
    int tempCount = 0;
};
#endif // MAINWINDOW_H
