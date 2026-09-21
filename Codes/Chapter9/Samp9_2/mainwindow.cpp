#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QLineSeries>
#include <QValueAxis>
#include <QRandomGenerator64>
#include <QButtonGroup>
#include <QMessageBox>

static const int RBTN_X_ID = 0;
static const int RBTN_Y_ID = 1;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    axisRBtnGroup = new QButtonGroup{this};
    axisRBtnGroup->addButton(ui->rBtnX, RBTN_X_ID);
    axisRBtnGroup->addButton(ui->rBtnY, RBTN_Y_ID);
    connect(axisRBtnGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onRadioIdClicked);

    qreal minValue = std::numeric_limits<qreal>::lowest();
    qreal maxValue = std::numeric_limits<qreal>::max();
    ui->dSpinMax->setRange(minValue, maxValue);
    ui->dSpinMin->setRange(minValue, maxValue);

    createChart();
    prepareData();
    updateFromChart();

    ui->splitter->setSizes({100,900});
    ui->rBtnX->setChecked(true);
    onRadioIdClicked(RBTN_X_ID);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::createChart()
{
    // 创建图表的各个部件
    QChart *chart = new QChart{};
    chart->setTitle(tr("简单函数曲线"));
    ui->chartView->setChart(chart);
    ui->chartView->setRenderHint(QPainter::Antialiasing);

    QLineSeries *series0 = new QLineSeries{};
    QLineSeries *series1 = new QLineSeries{};
    series0->setName(tr("Sin 曲线"));
    series1->setName(tr("Cos 曲线"));

    curSeries = series0; // 当前序列

    QPen pen;
    pen.setStyle(Qt::DotLine);
    pen.setWidth(2);
    pen.setColor(Qt::red);
    series0->setPen(pen);
    pen.setStyle(Qt::SolidLine);
    pen.setColor(Qt::blue);
    series1->setPen(pen);   // 折线序列的线条设置
    chart->addSeries(series0);
    chart->addSeries(series1);

    axisX = new QValueAxis{};
    curAxis = axisX;    // 当前坐标轴
    axisX->setRange(0, 10);
    axisX->setLabelFormat("%.1f"); // 标签格式
    axisX->setTickCount(11);
    axisX->setMinorTickCount(4);
    axisX->setTitleText(tr("time(secs)"));

    axisY = new QValueAxis{};
    axisY->setRange(-2, 2);
    axisY->setTitleText(tr("value"));
    axisY->setTickCount(5);
    axisY->setLabelFormat("%.2f");
    axisY->setMinorTickCount(4);

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series0->attachAxis(axisX);
    series0->attachAxis(axisY);
    series1->attachAxis(axisX);
    series1->attachAxis(axisY);
}

void MainWindow::prepareData()
{
    // 为序列生成数据
    QLineSeries *series0 = static_cast<QLineSeries*>(ui->chartView->chart()->series().at(0));
    QLineSeries *series1 = static_cast<QLineSeries*>(ui->chartView->chart()->series().at(1));

    series0->clear();
    series1->clear();

    qreal t = 0.0, y1, y2, intv = 0.1;
    qreal rd;
    int cnt = 100;
    for (int i = 0; i < cnt; ++i)
    {
        qreal rand = QRandomGenerator64::global()->bounded(10) - 5;
        y1 = qSin(t) + rand / 50;
        series0->append(t, y1);

        rand = QRandomGenerator64::global()->bounded(10) - 5;
        y2 = qCos(t) + rand / 50;
        series1->append(t, y2);
        t += intv;
    }

}

void MainWindow::updateFromChart()
{
    // 从图表上获取数据更新界面显示
    QChart *aChart = ui->chartView->chart();

    ui->editAxisTitle->setText(aChart->title());


    QMargins mg = aChart->margins();


    // TODO:
}

void MainWindow::updateAxisData()
{
    // 更新坐标轴信
    auto min = curAxis->min();
    auto max = curAxis->max();
    auto visible = curAxis->isVisible();

    ui->dSpinMin->setValue(min);
    ui->dSpinMax->setValue(max);
    ui->chkVisible->setChecked(visible);
}

void MainWindow::onRadioIdClicked(int id)
{
    switch(id)
    {
    case RBTN_X_ID:
    {
        curAxis = axisX;
        break;
    }
    case RBTN_Y_ID:
    {
        curAxis = axisY;
        break;
    }
    }
    if (curAxis != nullptr)
    {
        updateAxisData();
    }
}


void MainWindow::on_btnSetRange_clicked()
{
    // 设置坐标轴最大最小值和可见性
    if (curAxis == nullptr)
    {
        return;
    }
    auto min = ui->dSpinMin->value();
    auto max = ui->dSpinMax->value();

    if (min > max){
        QMessageBox::critical(this, tr("警告"), tr("最小值不能大于最大值"));
        return;
    }
    auto isVisible = ui->chkVisible->isChecked();

    curAxis->setRange(min, max);
    curAxis->setVisible(isVisible);
}


void MainWindow::on_btnSetTitle_clicked()
{
    // 设置图表标题
    ui->chartView->chart()->setTitle(ui->editAxisTitle->text());
}

