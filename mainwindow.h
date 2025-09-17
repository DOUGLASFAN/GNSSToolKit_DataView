#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QTimer>
#include <QFileDialog>
#include <QFile>
#include <entity/nmea.h>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void timeroutCallback();

    void on_actiondata_replay_triggered();

private:
    Ui::MainWindow *ui;
    QStandardItemModel *model;
    QTimer *timer;
    int currentIndex = 0;
    QVector<QString> nmeaStringVector;
    QVector<NMEA> nmeaList;

    void initNameTableView();
    void updateNameTableView();
    void initTimer();
    void parseLastNMEAString();
};
#endif // MAINWINDOW_H
