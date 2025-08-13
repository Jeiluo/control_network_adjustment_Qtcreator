#ifndef CALCULATE_H
#define CALCULATE_H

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
using namespace arma;

class Calculate
{
public:
    //计算近似坐标
    bool Calculate_approximation(Data_storage&);
    //定权
    bool Weight_determination(Data_storage&);
    //误差方程建立
    bool Error_equation(Data_storage&);
    //精度评定
    bool Accuracy_assess(Data_storage&);

    //私有变量的共有接口
    bool set_calculateApproximation(){return !calculate_approximation;}
    bool set_accracyAssess(){return !accuracy_assess;}
    Point* get_point()const{return point;}
    double get_pointaverageX()const{return point_averageX;}
    double get_pointaverageY()const{return point_averageY;}
    mat get_Manglenew()const{return M_anglenew;}
    mat get_Medgenew()const{return M_edgenew;}
    mat get_perror()const{return Perror;}
    mat get_xerror()const{return Xerror;}
    mat get_yerror()const{return Yerror;}
    mat get_miderror()const{return miderror;}
    mat get_qq()const{return qq;}
    mat get_elong()const{return E_long;}
    mat get_eshort()const{return E_short;}

    double Normalization(double);

private:
    //bool查看是否运行成功
    bool calculate_approximation = false;
    bool accuracy_assess = false;

    //所有点的中心点
    double point_averageX=0;
    double point_averageY=0;

    Point* point;
    //中误差
    mat miderror;
    //观测值误差
    mat obserror;
    //点位误差
    mat Xerror;
    mat Yerror;
    mat Perror;
    //误差椭圆的参数
    mat qq;
    mat E_long;
    mat E_short;

    //系数矩阵
    arma::mat Coefficient;
    //常数矩阵
    arma::vec Constant;
    arma::mat P;
    arma::mat Nbb;
    arma::vec dx;
    arma::mat V;

    arma::mat M_anglenew;
    arma::mat M_edgenew;
};

#endif // CALCULATE_H
