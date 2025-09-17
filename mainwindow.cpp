#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

// 主窗口构造函数
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);  // 初始化UI界面，由Qt Designer自动生成

    // 初始化存储NMEA字符串的向量容器
    nmeaStringVector = QVector<QString>();

    initTimer();        // 初始化定时器，用于定时更新数据
    initNameTableView();// 初始化表格视图，用于展示GPS数据
}

// 初始化定时器
void MainWindow::initTimer()
{
    timer = new QTimer();  // 创建定时器对象

    // 关联定时器超时信号到回调函数，实现定时更新功能
    connect(timer,&QTimer::timeout, this, &MainWindow::timeroutCallback);
}

// 定时器超时回调函数
void MainWindow::timeroutCallback()
{
    updateNameTableView();  // 超时后更新表格数据
    currentIndex++;         // 递增当前数据索引，准备下一次更新
}

// 初始化表格视图
void MainWindow::initNameTableView()
{
    // 创建表格数据模型，管理表格数据与视图的交互
    model = new QStandardItemModel();

    // 定义表格垂直表头（行标题），对应GPS数据的各个字段
    QStringList headers = QString("latitude,longitude,quality,fixMode,alitude,UTCTime,UTC.Date").split(",");

    model->setVerticalHeaderLabels(headers);  // 设置垂直表头

    // 将数据模型与UI表格控件绑定，实现数据与视图的关联
    ui->NameTableView->setModel(model);

    ui->NameTableView->horizontalHeader()->setVisible(false);  // 隐藏水平表头

    // 设置列宽自适应，使表格充满整个显示区域
    ui->NameTableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    updateNameTableView();  // 初始更新表格数据
}

// 更新表格视图数据（核心函数）
void MainWindow::updateNameTableView()
{
    // 检查是否已显示完所有数据，若已显示完则重置
    if(currentIndex >= nmeaList.size()){
        timer->stop();      // 停止定时器
        currentIndex = 0;   // 重置索引
        return ;
    }

    // 清空表格中现有数据，准备显示新数据
    model->removeColumns(0,model->columnCount());

    // 获取当前索引对应的NMEA数据对象
    NMEA nmea = nmeaList[currentIndex];

    // 从NMEA数据中提取GPRMC和GPGGA两种关键信息
    const GPRMC rmc = nmea.getRMC();  // GPRMC：推荐最小定位信息
    const GPGGA gga = nmea.getGGA();  // GPGGA：全球定位系统固定数据

    // 存储表格数据项的列表
    QList<QStandardItem*> items;

    // 添加纬度信息（数值+方向）
    items << new QStandardItem(QString("%1,%2").arg(rmc.getLatitude()).arg(rmc.getLatDirection()));

    // 添加经度信息（数值+方向）
    items << new QStandardItem(QString("%1,%2").arg(rmc.getLongitude()).arg(rmc.getLonDirection()));

    // 解析定位质量代码为中文描述
    QString quality ;
    switch(gga.getQuality().toInt()){
    case 0 : quality = "未定位" ; break;
    case 1 : quality = "SPS单点定位" ; break;
    case 2 : quality = "DGPS伪距差分定位" ; break;
    case 3 : quality = "PPS" ; break;
    case 4 : quality = "RTK固定解" ; break;
    case 5 : quality = "RTK浮点解" ; break;
    case 6 : quality = "正在估算" ; break;
    default : quality = "未知";
    }
    items << new QStandardItem(quality);

    // 添加定位模式信息
    items << new QStandardItem(rmc.getMode());
    // 添加海拔高度信息（带单位）
    items << new QStandardItem(QString("%1 m").arg(gga.getAltitude()));
    // UTC时间
    items << new QStandardItem(rmc.getUtcTime());
    // UTC日期
    items << new QStandardItem(rmc.getDate());

    // 可以变更样式
    // QStandardItem* latItem = new QStandardItem(rmc.getDate());
    // latItem->setFont(QFont("Arial", 10, QFont::Bold)); // 粗体字体
    // items << latItem;


    // 将数据项添加到表格模型中，更新视图
    model->appendColumn(items);

    currentIndex++;  // 递增索引，准备下一次更新
}

// 析构函数，释放资源
MainWindow::~MainWindow()
{
    delete model;   // 释放表格数据模型
    delete timer;   // 释放定时器
    delete ui;      // 释放UI资源
}

// "数据重放"动作触发的槽函数（核心功能：加载并解析NMEA文件）
void MainWindow::on_actiondata_replay_triggered()
{
    // 弹出文件选择对话框，让用户选择NMEA数据文件
    QString fileName = QFileDialog::getOpenFileName(this, "打开NMEA数据文本文件", "", "NMEA文件(*.nmea *.txt)");
    if(fileName.isEmpty()) return;  // 用户取消选择则返回

    qDebug() << "selected file path:" << fileName;  // 输出选中的文件路径

    QFile file(fileName);
    // 尝试以只读文本模式打开文件
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file " << fileName;  // 打开失败则输出错误信息
        return;
    }

    QTextStream in(&file);  // 创建文本流用于读取文件内容
    while (!in.atEnd()) {   // 循环读取文件每一行
        QString line = in.readLine().trimmed();  // 读取一行并去除首尾空白
        if(line.isEmpty()) continue;             // 跳过空行

        // 当遇到GPRMC语句时，解析之前收集的NMEA字符串组
        if(line.startsWith("$GPRMC")) parseLastNMEAString();

        // 将当前行添加到NMEA字符串向量中
        nmeaStringVector.append(line);
    }

    parseLastNMEAString();  // 解析文件末尾剩余的NMEA字符串组

    file.close();  // 关闭文件

    qDebug() << "nmeaStringVector list length:" << nmeaList.length();  // 输出解析到的数据数量

    // 如果解析到有效数据，启动定时器（1秒间隔）开始数据展示
    if(!nmeaList.isEmpty())
    {
        timer->start(1000);
    }
}

// 解析收集到的NMEA字符串组（核心解析函数）
void MainWindow::parseLastNMEAString()
{
    if(nmeaStringVector.isEmpty()) return;  // 若没有数据则返回

    // 调用NMEA类的静态方法解析一组NMEA字符串，转换为NMEA对象
    NMEA nmea = NMEA::fromNMEAStrings(nmeaStringVector);

    nmeaList.append(nmea);  // 将解析后的NMEA对象添加到列表中

    nmeaStringVector.clear();  // 清空已解析的字符串向量，准备接收下一组数据
}
