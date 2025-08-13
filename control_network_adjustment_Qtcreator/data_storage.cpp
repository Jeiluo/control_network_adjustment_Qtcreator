#include "data_storage.h"

#define THRESHOLD 1e-6
#define ROW 206264.80624709

//度分秒转弧度
double Data_storage::dms2rad(double dms)
{
    int degree = int(dms);
    int minute = int((dms-degree)*100);
    double second = ((dms-degree)*100-minute)*100;

    double deg = degree+minute/60.0+second/3600.0;
    double rad = deg*M_PI/180.0;

    return rad;
}

//弧度转度分秒
double Data_storage::rad2dms(double rad)
{
    double deg = rad*180.0/M_PI;
    int degree = int(deg);
    int minute = int((deg-degree)*60.0);
    double second = ((deg-degree)*60-minute)*60.0;
    double dms = degree+minute/100.0+second/10000.0;

    return dms;

}

void clear()
{

}

bool Data_storage::Read_file()
{
    QString data_all;

    QString file_pace = QFileDialog::getOpenFileName(
        nullptr,
        "选择要打开的文件",
        QDir::homePath(),
        "数据文件(*.dat);;所有文件(*)"
        );

    if (file_pace.isEmpty())
    {
        QMessageBox::warning(nullptr,"warning","用户取消了选择文件");
        return false;
    }

    QFile file(file_pace);
    if(!file.open(QIODevice::ReadOnly|QIODevice::Text))
    {
        QMessageBox::warning(nullptr,"warning","无法打开文件！");
        return false;
    }
    data_all = file.readAll();
    //以换行分割
    data_array=data_all.split('\n');
    array=data_array.length();

    //读取文件状态设置为真
    read_file = true;
    return true;
}

bool Data_storage::Data_classification()
{
    if(!read_file)
    {
        QMessageBox::warning(nullptr,"warning","数据为空，请先选择dat文件！");
        return false;
    }

    //已知点读取
    point_num_known = data_array[0].toInt();
    //只有纯数字toInt才能转换，其余的都为0(false)
    if(!point_num_known)
    {
        QMessageBox::warning(nullptr,"warning","数据存在异常，请检查已知点数据。强制关闭程序");
        return false;
    }
    point_known = new Point[point_num_known];
    for(int i=0;i<point_num_known;i++)
    {
        point_known[i].point_name = data_array[i+1].split(',')[0];
        point_known[i].point_X = data_array[i+1].split(',')[1].toDouble();
        point_known[i].point_Y = data_array[i+1].split(',')[2].toDouble();
        point_known[i].status =true;

    }

    //未知点读取
    point_num_unknown = data_array[point_num_known+1].toInt();
    if(!point_num_unknown)
    {
        QMessageBox::warning(nullptr,"warning","数据存在异常，请检查未知点数据。强制关闭程序");
        return false;
    }
    point_unknown = new Point[point_num_unknown];
    for(int i=0;i<point_num_unknown;i++)
    {
        point_unknown[i].point_name = data_array[point_num_known+2].split(',')[i];
    }

    //边读取
    triedge_num = data_array[point_num_known+3].toInt();
    if(!triedge_num)
    {
        QMessageBox::warning(nullptr,"warning","数据存在异常，请检查边长数据。强制关闭程序");
        return false;
    }
    triedge = new Triedge[triedge_num];
    for(int i=0;i<triedge_num;i++)
    {
        triedge[i].edge_start = data_array[i+point_num_known+4].split(',')[0];
        triedge[i].edge_end = data_array[i+point_num_known+4].split(',')[1];
        triedge[i].edge_length = data_array[i+point_num_known+4].split(',')[2].toDouble();
    }

    //角读取
    angle_num = data_array[point_num_known+triedge_num+4].toInt();
    if(!angle_num)
    {
        QMessageBox::warning(nullptr,"warning","数据存在异常，请检查角度数据。强制关闭程序");
        return false;
    }
    angle = new Angle[angle_num];

    for(int i=0;i<angle_num;i++)
    {
        int num = i+point_num_known+triedge_num+5;

        angle[i].angle_benchmark = data_array[num].split(',')[0];
        angle[i].angle_aimming = data_array[num].split(',')[1];
        angle[i].angle = dms2rad(data_array[num].split(',')[2].toDouble());

        if(!angle[i].angle)
            ++baseline;
    }

    int t = point_num_known+point_num_unknown;

    //角，边矩阵初始化
    M_angle = arma::ones<arma::mat>(t,t);
    M_edge = arma::ones<arma::mat>(t,t);

    //点指针分配内存
    point_approximation =
        new Point[point_num_known+point_num_unknown];

    for(int i = 0;i<point_num_unknown;i++)
    {
        point_approximation[i+point_num_known].point_name =
            point_unknown[i].point_name;
        point_approximation[i+point_num_known].point_X =
            point_unknown[i].point_X;
        point_approximation[i+point_num_known].point_X =
            point_unknown[i].point_Y;
    }

    for(int i =0;i<point_num_known;i++)
    {
        point_approximation[i].point_name =point_known[i].point_name;
        point_approximation[i].point_X =point_known[i].point_X;
        point_approximation[i].point_Y =point_known[i].point_Y;
        point_approximation[i].status = true;
    }

    //二维矩阵的行对应的点为设站点，列对应的点为为照准点，两个点之间不相连的为1
    for(int i = 0;i<point_num_known+point_num_unknown;i++)
        for(int j =0;j<point_num_known+point_num_unknown;j++)
            for(int k = 0;k<angle_num;k++)
                if((point_approximation[i].point_name ==angle[k].angle_benchmark)&&
                    point_approximation[j].point_name==angle[k].angle_aimming)
                    M_angle(i,j)=angle[k].angle;

    //边矩阵是对称矩阵，上三角或下三角就可以表示所有边，两个点之间没测距离的为1
    for(int i = 0;i<point_num_known+point_num_unknown;i++)
        for(int j =0;j<point_num_known+point_num_unknown;j++)
            for(int k = 0;k<triedge_num;k++)
                if(((point_approximation[i].point_name==triedge[k].edge_start)&&
                     (point_approximation[j].point_name==triedge[k].edge_end))||
                    ((point_approximation[j].point_name==triedge[k].edge_start)&&
                     (point_approximation[i].point_name==triedge[k].edge_end)))
                {
                    M_edge(i,j) = triedge[k].edge_length;
                }

    //完善边矩阵，两个点相连但没测边的为0，不相连的为1
    for(int i = 0;i<point_num_known+point_num_unknown;i++)
    {
        for(int j =0;j<point_num_known+point_num_unknown;j++)
            if((M_angle(i,j)==0&&(M_edge(i,j)==1)))
                M_edge(i,j)=M_edge(j,i)=0;
    }

    //释放掉后面不用的指针
    delete[] point_known;
    delete[] point_unknown;
    point_known = nullptr;
    point_unknown = nullptr;

    //将数据初始化的函数状态设置为真
    data_classfication = true;
    return true;
}
