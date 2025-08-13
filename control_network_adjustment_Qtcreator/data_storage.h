#ifndef DATA_STORAGE_H
#define DATA_STORAGE_H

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


using namespace arma;

//Store the point number and the coordinates of the point
struct Point
{
    bool status=false;

    QString point_name;
    double point_X;
    double point_Y;
    double point_num;

    Point(QString point_name = "",int point_num = 0,
          double point_X = 0.0,double point_Y = 0.0){}
};

//Store the beginning and end dot number and the length of the egde
struct Triedge
{
    QString edge_start;
    QString edge_end;

    double edge_length;

    Triedge(QString edge_start ="",QString edge_end = "",
            int edge_num = 0,double egde_length = 0.0){}
};

//Store the angle size and direction of rotation
struct Angle
{
    QString angle_benchmark;
    QString angle_aimming;

    double angle;
    Angle(double angle = 0.0,QString angle_benchmark = "",
          QString angle_aimming = ""){}
};

class Data_storage
{
public:
    //已知点+位置点
    Point* point_approximation;

    double dms2rad(double);
    double rad2dms(double);
    //文件读取
    bool Read_file();
    //数据预处理
    bool Data_classification();

    //为各个私有变量建立共有接口
    bool get_readFile()const{return read_file;}
    bool get_dataClassfication()const{return data_classfication;}
    bool set_readFile(){return !read_file;}
    bool set_dataClassfication(){return !data_classfication;}
    int get_pointNumKnown()const{return point_num_known;}
    int get_pointNumUnknown()const{return point_num_unknown;}
    int get_triedgeNum()const{return triedge_num;}
    int get_angleNum()const{return angle_num;}
    int get_baseline()const{return baseline;}
    Point* get_pointKnown()const{return point_known;}
    Point* get_pointUnknown()const{return point_unknown;}
    Triedge* get_triedge()const{return triedge;}
    Angle* get_angle()const{return angle;}
    mat get_Mangle()const{return M_angle;}
    mat get_Medge()const{return M_edge;}

private:
    //bool查看是否运行成功
    bool read_file = false;
    bool data_classfication = false;

    //已知点数目
    int point_num_known;
    //未知点数目
    int point_num_unknown;
    //边的数目
    int triedge_num;
    //角度数目
    int angle_num;
    int baseline=0;

    //各结构体指针
    Point* point_known;
    Point* point_unknown;
    Triedge* triedge;
    Angle* angle;

    //将角，边组成二维数组
    arma::mat M_angle;
    arma::mat M_edge;
    arma::mat M_tangle;

    QString last_dir = QDir::homePath();
    int array;
    QStringList data_array;
};

#endif // DATA_STORAGE_H
