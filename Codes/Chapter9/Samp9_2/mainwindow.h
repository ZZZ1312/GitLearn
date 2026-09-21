#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLineSeries;
class QValueAxis;
class QButtonGroup;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
     Ui::MainWindow *ui;
    QLineSeries *curSeries;             // 当前序列
    QValueAxis *curAxis;                // 当前坐标轴
    QValueAxis *axisX, *axisY;

    /* UI 组件 */
    QButtonGroup *axisRBtnGroup;        // 选择轴的按钮组

private:
    void createChart();                 // 创建图表

    void prepareData();                 // 更新数据

    void updateFromChart();             // 从图表更新到界面

    void updateAxisData();              // 更新坐标轴信息

private slots:
    void onRadioIdClicked(int id);

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnSetRange_clicked();
    void on_btnSetTitle_clicked();
};
#endif // MAINWINDOW_H
