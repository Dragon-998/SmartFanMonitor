#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "protocolparser.h"
#include <QMessageBox>
#include <QDateTime>
#include <QScrollBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , serialManager(new SerialManager(this))
{
    ui->setupUi(this);
    chartManager = new ChartManager(ui->chartView,this);
    ui->speedLabel_2->setAlignment(Qt::AlignCenter);
    ui->thresholdLabel_2->setAlignment(Qt::AlignCenter);
    ui->thresholdBox->setDecimals(1);
    ui->thresholdBox->setSingleStep(0.5);
    initUi();

    connect(ui->reFreshBtn, &QPushButton::clicked,this, &MainWindow::scanPorts);

    connect(ui->startBtn, &QPushButton::clicked,this, &MainWindow::openOrCloseSerial);

    connect(serialManager, &SerialManager::lineReceived,this, &MainWindow::handleSerialLine);

    connect(serialManager, &SerialManager::errorOccurred,this, &MainWindow::handleSerialError);

    connect(ui->autoBtn,&QPushButton::clicked,this,&MainWindow::setAutoMode);

    connect(ui->manualBtn,&QPushButton::clicked,this,&MainWindow::setManualMode);

    connect(ui->openFanBtn,&QPushButton::clicked,this,&MainWindow::fanOn);

    connect(ui->closeFanBtn,&QPushButton::clicked,this,&MainWindow::fanOff);

    connect(ui->speedBtn,&QPushButton::clicked,this,&MainWindow::setSpeed);

    connect(ui->thresholdBtn,&QPushButton::clicked,this,&MainWindow::setTempThreshold);

    connect(ui->saveBtn, &QPushButton::clicked,this, &MainWindow::startSaveCsv);

    connect(ui->stopBtn, &QPushButton::clicked,this, &MainWindow::stopSaveCsv);

    connect(ui->clearLogBtn, &QPushButton::clicked,this, &MainWindow::clearLog);

    connect(ui->clearChartBtn, &QPushButton::clicked,this, &MainWindow::clearChart);

    connect(ui->exportLogBtn,&QPushButton::clicked,this,&MainWindow::exportLog);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::scanPorts()
{
    QString currentItem = ui->portBox->currentText();
    ui->portBox->clear();
    QStringList ports = serialManager->getAvailablePorts();
    ui->portBox->addItems(ports);
    int index = ports.indexOf(currentItem);
    if(index>=0){
        ui->portBox->setCurrentIndex(index);
    }
    if(ports.isEmpty()){
        statusBar()->showMessage("未发现串口");
    }
    else{
        statusBar()->showMessage("发现串口: "+ports.join(","));
    }
}

void MainWindow::openOrCloseSerial()
{
    if(serialManager->isOpen()){
        serialManager->closeSerial();
        ui->startBtn->setText("打开串口");
        ui->reFreshBtn->setEnabled(true);
        ui->portBox->setEnabled(true);
        ui->baudBox->setEnabled(true);
        statusBar()->showMessage("串口已关闭");
        return;
    }

    QString currentSerialPort = ui->portBox->currentText();
    if(currentSerialPort.isEmpty()){
        statusBar()->showMessage("串口未选择");
        return;
    }
    int baudRate = ui->baudBox->currentText().toInt();
    bool ok = serialManager->openSerial(currentSerialPort,baudRate);
    if(ok){
        ui->startBtn->setText("关闭串口");
        ui->reFreshBtn->setEnabled(false);
        ui->portBox->setEnabled(false);
        ui->baudBox->setEnabled(false);
        statusBar()->showMessage("串口已连接: "+currentSerialPort);
    }else{
        QMessageBox::warning(this,"失败","串口打开失败");
    }

}

void MainWindow::handleSerialLine(QString line)
{
    showRawData(line);
    FanData fanData;
    if(protocolParser::parse(line,fanData)){
        updateDeviceUi(fanData);
        chartManager->addPoint(fanData.temp);
        checkAlarm(fanData);
        updateTempStats(fanData.temp);
        if(logger.isOpen()){
            logger.save(fanData);
        }
    }
}

void MainWindow::handleSerialError(QString error)
{
    QMessageBox::warning(this,"串口错误",error);
    statusBar()->showMessage("串口错误: "+error);
}

void MainWindow::updateDeviceUi(const FanData &data)
{
    ui->tempLabel->setText(QString::number(data.temp)+" ℃");
    ui->humLabel->setText(QString::number(data.hum)+" %");
    ui->fanLabel->setText(data.fan);
    ui->speedLabel->setText(QString::number(data.speed)+" %");
    ui->modeLabel->setText(data.mode);
}

void MainWindow::checkAlarm(const FanData &data)
{
    if(data.temp >= alarmTemp){
        ui->tempLabel->setStyleSheet("color:red;font-weight:bold;");
        statusBar()->showMessage("温度过高");
    }else{
        ui->tempLabel->setStyleSheet("");
        statusBar()->showMessage("运行正常");
    }
}

void MainWindow::setAutoMode()
{
    serialManager->sendCommand("MODE_AUTO");
    statusBar()->showMessage("已发送:自动模式");
}

void MainWindow::setManualMode()
{
    serialManager->sendCommand("MODE_MANUAL");
    statusBar()->showMessage("已发送:手动模式");
}

void MainWindow::fanOn()
{
    serialManager->sendCommand("FAN_ON");
    statusBar()->showMessage("已发送:开风扇");
}

void MainWindow::fanOff()
{
    serialManager->sendCommand("FAN_OFF");
    statusBar()->showMessage("已发送:关风扇");
}

void MainWindow::setSpeed()
{
    int speed = ui->speedBox->value();
    serialManager->sendCommand("SET_SPEED:"+QString::number(speed));
    statusBar()->showMessage("已发送:设置转速"+QString::number(speed));
}

void MainWindow::setTempThreshold()
{
    alarmTemp = ui->thresholdBox->value();
    serialManager->sendCommand("SET_TEMP:"+QString::number(alarmTemp));
    statusBar()->showMessage("已发送:设置阈值"+QString::number(alarmTemp)+" ℃");
}

void MainWindow::startSaveCsv()
{
    QString fileName = QFileDialog::getSaveFileName(this,"保存csv文件","fan_Data.csv","*.csv");
    if(fileName.isEmpty()){
        return;
    }
    if(logger.open(fileName)){
        statusBar()->showMessage("csv保存已打开");
    }else {
        QMessageBox::warning(this,"错误","csv文件创建失败");
    }
}

void MainWindow::stopSaveCsv()
{
    logger.close();
    statusBar()->showMessage("csv文件保存停止");
}

void MainWindow::clearLog()
{
    ui->recvEdit->clear();
}

void MainWindow::clearChart()
{
    chartManager->clear();

    maxTemp = -1000;
    minTemp = 1000;
    sumTemp = 0;
    tempCount = 0;

    ui->maxTempLabel->setText("最高温度：-- ℃");
    ui->minTempLabel->setText("最低温度：-- ℃");
    ui->avgTempLabel->setText("平均温度：-- ℃");

    statusBar()->showMessage("曲线和统计信息已清空");
}

void MainWindow::exportLog()
{
    QString fileName = QFileDialog::getSaveFileName(this,"导出运行日志","run_log.txt","*.txt");
    if(fileName.isEmpty()){
        return;
    }
    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QMessageBox::warning(this,"错误","日志保存失败");
    }
    QTextStream out(&file);
    out << ui->recvEdit->toPlainText();
    file.close();
    statusBar()->showMessage("运行日志已导出");
}

void MainWindow::updateTempStats(double temp)
{
    if (temp > maxTemp) {
        maxTemp = temp;
    }

    if (temp < minTemp) {
        minTemp = temp;
    }

    sumTemp += temp;
    tempCount++;

    double avgTemp = sumTemp / tempCount;

    ui->maxTempLabel->setText(
        "最高温度：" + QString::number(maxTemp, 'f', 1) + " ℃"
    );

    ui->minTempLabel->setText(
        "最低温度：" + QString::number(minTemp, 'f', 1) + " ℃"
    );

    ui->avgTempLabel->setText(
        "平均温度：" + QString::number(avgTemp, 'f', 1) + " ℃"
    );
}

void MainWindow::initUi()
{
    ui->baudBox->clear();
    ui->baudBox->addItem("115200");
    ui->baudBox->addItem("9600");
    ui->baudBox->setCurrentText("115200");
    ui->tempLabel->setText("-- ℃");
    ui->humLabel->setText("-- %");
    ui->fanLabel->setText("--");
    ui->modeLabel->setText("--");
    ui->speedLabel->setText("-- %");
    statusBar()->showMessage("未连接");
    ui->speedBox->setRange(0,100);
    ui->speedBox->setValue(80);
    ui->thresholdBox->setRange(0,100);
    ui->thresholdBox->setValue(38.0);
    ui->maxTempLabel->setText("最高温度：-- ℃");
    ui->minTempLabel->setText("最低温度：-- ℃");
    ui->avgTempLabel->setText("平均温度：-- ℃");

    this->setStyleSheet(
        "QMainWindow { background-color: #f5f7fa; }"
        "QLabel { font-size: 14px; }"
        "QPushButton {"
        "   background-color: #2d8cf0;"
        "   color: white;"
        "   border-radius: 6px;"
        "   padding: 6px 12px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #57a3f3;"
        "}"
        "QPushButton:disabled {"
        "   background-color: #c5c8ce;"
        "}"
        "QPlainTextEdit {"
        "   background-color: #1e1e1e;"
        "   color: #00ff66;"
        "   font-family: Consolas;"
        "   font-size: 13px;"
        "}"
        "QComboBox, QSpinBox, QDoubleSpinBox {"
        "   padding: 4px;"
        "   background-color: white;"
        "}"
    );
}

void MainWindow::showRawData(QString line)
{
    QString date = QDateTime::currentDateTime().toString("yy-MM-dd hh:mm:ss");
    ui->recvEdit->appendPlainText(date+line);
    ui->recvEdit->verticalScrollBar()->setValue(ui->recvEdit->verticalScrollBar()->maximum());
}

