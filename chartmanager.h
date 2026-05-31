#ifndef CHARTMANAGER_H
#define CHARTMANAGER_H

#include <QObject>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

class ChartManager : public QObject
{
    Q_OBJECT
public:
    explicit ChartManager(QChartView *view , QObject *parent = nullptr);
    void addPoint(double temp);
    void clear();

private:
    QChart *chart;
    QLineSeries *line;
    QValueAxis *axisX;
    QValueAxis *axisY;
    int timeCount;

signals:
};

#endif // CHARTMANAGER_H
