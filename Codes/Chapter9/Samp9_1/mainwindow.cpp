#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QtCharts>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    createChart();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::createChart()
{
    // 创建图表
    QChartView *chartView = new QChartView{this};
    QChart *chart = new QChart{};
    chart->setTitle(tr("简单函数曲线"));
    chartView->setChart(chart);
    this->setCentralWidget(chartView);

    // 创建折线序列
    QLineSeries *series0 = new QLineSeries{};
    QLineSeries *series1 = new QLineSeries{};
    series0->setName(tr("Sin 曲线"));
    series1->setName(tr("Cos 曲线"));
    chart->addSeries(series0);
    chart->addSeries(series1);

    // 序列添加数值
    qreal t = 0.0, y1, y2, intv = 0.1;
    int cnt = 100;
    for (int i = 0; i < cnt; ++i)
    {
        y1 = qSin(t);
        series0->append(t, y1);
        y2 = qSin(t + 20);
        series1->append(t, y2);
        t += intv;
    }

    // 创建坐标轴
    QValueAxis *axisX = new QValueAxis{};
    axisX->setRange(0, 10);
    axisX->setTitleText(tr("time(secs)"));

    QValueAxis *axisY = new QValueAxis{};
    axisY->setRange(-2, 2);
    axisY->setTitleText(tr("value"));

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    series0->attachAxis(axisX);
    series0->attachAxis(axisY);
    series1->attachAxis(axisX);
    series1->attachAxis(axisY);
}