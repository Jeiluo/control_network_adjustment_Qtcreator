#ifndef CONTROL_NETWORK_ADJUSTMENT_H
#define CONTROL_NETWORK_ADJUSTMENT_H

#include <QMainWindow>
#include <QWidget>
#include <QPushButton>

#include <armadillo>
#include <qmath.h>

#include <QMessageBox>
#include <QFile>
#include <QFileDialog>
#include <QSaveFile>

#include <QStandardPaths> //获取系统标准路径

#include <QPainter>
#include <QPainterPath>//定义复杂路径(贝塞尔曲线)，供QPainter使用
#include <QGraphicsPathItem>//用于在QGraghicScene中显示路径的图形

#include <QStandardItemModel>//用于(QListView,QTableView)等结构化数据
#include <QRandomGenerator>//生成高质量随机数

#include <QTextStream>//读写QFile或字符串时格式化文本
#include <QKeySequence>//定义键盘快捷键

#include <QDateTime>//处理日期和时间(获取当前时间、格式化等)
#include <QPropertyAnimation>//属性动画(平滑改变空间的属性值、eg位置、透明度)

#include <QVBoxLayout>//垂直布局管理

#include<data_storage.h>
#include<calculate.h>
using namespace arma;
QT_BEGIN_NAMESPACE
namespace Ui
{
class control_network_adjustment;
}
QT_END_NAMESPACE

class control_network_adjustment : public QMainWindow
{
    Q_OBJECT

public:
    control_network_adjustment(QWidget *parent = nullptr);
    ~control_network_adjustment();
    bool open=false;
    bool estimate=false;
    bool adjustment=false;
    bool diagram=false;

    void revive();
    void showInDialog();
    void Draw();

private slots:
    //菜单的各个接口
    void onOpen();
    void onClear();
    void onClose();
    void onDiagram();
    void onEstimate();
    void onAdjustment();
    void onReport();
    void onPhoto();
    void onLayer();
    void onEnlarge();
    void onShrink();

    //报告生成
    void generateReport();

private:
    Ui::control_network_adjustment *ui;
    //各类的对象，方便调用
    Data_storage cite;
    Calculate ob;
    int S=1;
    //菜单
    QStandardItemModel *model;
    QGraphicsScene* scene;
    QMenu* menu1;
    QMenu* menu2;
    QMenu* menu3;
    QMenu* menu4;
    QMenu* menu5;
    QAction *act1;
    QAction *act2;
    QAction *act3;
    QAction *act4;
    QAction *act5;
    QAction *act6;
    QAction *act7;
    QAction *act8;
    QAction *act9;
    QAction *act10;
    QAction *act11;
};

#endif // CONTROL_NETWORK_ADJUSTMENT_H
