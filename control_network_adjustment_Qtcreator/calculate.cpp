#include "calculate.h"

#define THRESHOLD 1e-6  //防止除数为零而加的微小量
#define ROW 3600.0*180.0/M_PI

//归一化
double Calculate::Normalization(double t)
{
    t=t-round(t/(M_PI))*M_PI;
    return t;
}

bool Calculate::Weight_determination(Data_storage& cite)
{
    arma::vec weight = ones<vec>(cite.get_angleNum()+cite.get_triedgeNum());

    int k=0;
    for(int i=0;i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
        for(int j=i;j<cite.get_pointNumKnown()+cite.get_pointNumUnknown();j++)
            if(cite.get_Medge()(i,j)&&(cite.get_Medge()(i,j)-1))
                weight((k++)+cite.get_angleNum())=100.0/cite.get_Medge()(i,j);


    //组成对角阵
    P = diagmat(weight);
    return true;
}

bool Calculate::Calculate_approximation(Data_storage& cite)
{
    if(!(cite.get_readFile()))
    {
        QMessageBox::warning(nullptr,"warning","数据为空，请先选择dat文件！");
        return false;
    }

    point = new Point[cite.get_pointNumKnown()+cite.get_pointNumUnknown()];
    //所有点状态判断
    bool Status_all = false;
    while(!Status_all)
    {
        //概算点坐标总体状态
        //由角矩阵出发，行数i对应的点为测站点
        for(int i=0;i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
        {
            //逐一查看点的状态
            for(int j=cite.get_pointNumKnown();
                 j<cite.get_pointNumKnown()+cite.get_pointNumUnknown();j++)
                if(!cite.point_approximation[j].status)
                    break;
                else if(cite.point_approximation[j].status&&
                         (j==cite.get_pointNumKnown()+cite.get_pointNumUnknown()-1))
                    Status_all=true;

            //设站点的状态
            if(!cite.point_approximation[i].status)
                continue;
            //由角矩阵出发，列数j对应的点为照准点
            for(int j=0;j<cite.get_pointNumKnown()+cite.get_pointNumUnknown();j++)
            {
                if(cite.get_Mangle()(i,j)==1)
                    continue;
                if(cite.get_Mangle()(i,j)==0)
                {
                    //j已知，k未知
                    //情况一：j->i->k
                    if(cite.point_approximation[j].status)
                        for(int k=0;k<cite.get_pointNumKnown()+cite.get_pointNumUnknown();k++)
                        {
                            //如果行进方向的点已知或者照准点与未知点重合，跳出当前循环
                            if(cite.point_approximation[k].status||(k==j))
                                continue;
                            if(k==i)
                                continue;
                            //角度已知且不为0
                            if(cite.get_Medge()(i,k)==0)
                                continue;
                            if(cite.get_Medge()(i,k)==1)
                                continue;
                            if((cite.get_Mangle()(i,k)-1))
                            //i,k由角对应的边已知
                            {
                                double x1=cite.point_approximation[j].point_X;
                                double x2=cite.point_approximation[i].point_X;
                                double y1=cite.point_approximation[j].point_Y;
                                double y2=cite.point_approximation[i].point_Y;
                                double rotate =cite.get_Mangle()(i,k);
                                double d=cite.get_Medge()(i,k);
                                double angle=atan((y2-y1)/(x2-x1));
                                //象限判断
                                if((y2<y1)&&(x2>x1))
                                    angle+=2*M_PI;
                                else if(x2<x1)
                                    angle+=M_PI;
                                //按情况一行进必为左角
                                cite.point_approximation[k].point_X=x2+d*cos(angle+rotate-M_PI);
                                cite.point_approximation[k].point_Y=y2+d*sin(angle+rotate-M_PI);
                                //更新点的状态
                                cite.point_approximation[k].status=true;
                            }
                        }
                    //照准点未知
                    else if(!cite.point_approximation[j].status)
                    {
                        for(int k=0;k<cite.get_pointNumKnown()+cite.get_pointNumUnknown();k++)
                        {
                            if(k==j)
                                continue;
                            if(k==i)
                                continue;
                            if(cite.get_Mangle()(i,k)==1)
                                continue;
                            //情况二j<-i<-k
                            //k点已知，算j点
                            if(cite.point_approximation[k].status)
                            {
                                //i,j对应的边已知
                                if((cite.get_Medge()(i,j)-1)&&cite.get_Medge()(i,j))
                                {
                                    double x1=cite.point_approximation[k].point_X;
                                    double x2=cite.point_approximation[i].point_X;
                                    double y1=cite.point_approximation[k].point_Y;
                                    double y2=cite.point_approximation[i].point_Y;
                                    double rotate =cite.get_Mangle()(i,k);
                                    double d=cite.get_Medge()(i,j);
                                    double angle=atan((y2-y1)/(x2-x1));
                                    //象限判断
                                    if((y2<y1)&&(x2>x1))
                                        angle+=2*M_PI;
                                    else if(x2<x1)
                                        angle+=M_PI;
                                    //按情况一行进必为右角
                                    cite.point_approximation[j].point_X=x2+d*cos(angle-rotate+M_PI);
                                    cite.point_approximation[j].point_Y=y2+d*sin(angle-rotate+M_PI);
                                    //更新点的状态
                                    cite.point_approximation[j].status=true;
                                }
                            }
                        }
                    }
                }
            }

            //情况三
            for(int j=0;j<cite.get_pointNumKnown()+cite.get_pointNumUnknown();j++)
            {
                if(cite.get_Mangle()(i,j)==1)
                    continue;
                if(cite.get_Mangle()(i,j)==0)
                    continue;
                //两个设站点瞄照准点的角度都已知且不为0
                if(cite.get_Mangle()(i,j)&&cite.get_Mangle()(i,j))
                {
                    if(cite.point_approximation[j].status)
                        for(int k=0;k<cite.get_pointNumKnown()+cite.get_pointNumUnknown();k++)
                        {
                            if(cite.get_Mangle()(i,k)==1)
                                continue;
                            if(cite.get_Mangle()(i,k)==0)
                                continue;
                            if(cite.point_approximation[k].status)
                                continue;
                            if(k==j)
                                continue;
                            if(cite.get_Medge()(i,j)==0)
                                continue;
                            if(cite.get_Medge()(i,j)-1)
                            {
                                double x1=cite.point_approximation[j].point_X;
                                double x2=cite.point_approximation[i].point_X;
                                double y1=cite.point_approximation[j].point_Y;
                                double y2=cite.point_approximation[i].point_Y;
                                double rotate =abs(cite.get_Mangle()(i,k)-cite.get_Mangle()(i,j));
                                double d=cite.get_Medge()(i,k);
                                double angle=atan((y2-y1)/(x2-x1));
                                double angle_0=0;
                                //象限判断
                                if((y2<y1)&&(x2>x1))
                                    angle+=2*M_PI;
                                else if(x2<x1)
                                    angle+=M_PI;

                                if(cite.get_Mangle()(i,j)<cite.get_Mangle()(i,k))
                                    angle_0=angle+rotate-M_PI;
                                else
                                    angle_0=angle-rotate+M_PI;

                                cite.point_approximation[k].point_X=x2+d*cos(angle_0);
                                cite.point_approximation[k].point_Y=y2+d*sin(angle_0);
                                //更新点的状态
                                cite.point_approximation[k].status=true;
                            }
                        }
                }
            }
        }

        //循环停止条件
        if(Status_all)
            break;
    }

    //计算所有点的中心点，方便画图的比例缩放
    for(int i=0;i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
    {
        point_averageX+=cite.point_approximation[i].point_X;
        point_averageY+=cite.point_approximation[i].point_Y;
    }

    point_averageX =point_averageX/(cite.get_pointNumKnown()+cite.get_pointNumUnknown());
    point_averageY =point_averageY/(cite.get_pointNumKnown()+cite.get_pointNumUnknown());

    calculate_approximation = true;
    return true;
}


bool Calculate::Error_equation(Data_storage& cite)
{
    if(!calculate_approximation)
    {
        QMessageBox::warning(nullptr,"warning","请先进行坐标概算！");
        return false;
    }

    //平差后的角，边矩阵
    M_anglenew = cite.get_Mangle();
    M_edgenew = cite.get_Medge();

    //系数矩阵
    Coefficient =zeros<mat>
        (cite.get_angleNum()+cite.get_triedgeNum(),
         cite.get_pointNumUnknown()*2+cite.get_baseline());
    //常数项矩阵
    Constant = zeros<vec>(cite.get_angleNum()+cite.get_triedgeNum());
    //坐标平差值
    dx = zeros<vec>(cite.get_pointNumUnknown()*2+cite.get_baseline());
    Nbb = zeros<mat>
        (cite.get_pointNumUnknown()*2+cite.get_baseline(),
         cite.get_pointNumUnknown()*2+cite.get_baseline());

    //分角边分别求系数矩阵和常数矩阵
    vec f_angle = zeros<mat>(cite.get_angleNum());
    vec f_edge = zeros<mat>(cite.get_triedgeNum());
    mat B_angle = zeros<mat>
        (cite.get_angleNum(),cite.get_pointNumUnknown()*2+cite.get_baseline());
    mat B_edge = zeros<mat>
        (cite.get_triedgeNum(),cite.get_pointNumUnknown()*2+cite.get_baseline());

    int yy=3;
    while(yy)
    {
        for(int i=0;i<cite.get_pointNumUnknown();i++)
        {
            cite.point_approximation[i+cite.get_pointNumKnown()].point_X+=dx(2*i)/1000.0;
            cite.point_approximation[i+cite.get_pointNumKnown()].point_Y+=dx(2*i+1)/1000.0;
        }
        int m=-1;
        for(int i=0;i<cite.get_pointNumUnknown()+cite.get_pointNumKnown();i++)
        {
            //寻找角度为0的点
            //Z为起始方位角
            double Z=0;
            for(int j=0;j<cite.get_pointNumUnknown()+cite.get_pointNumKnown();j++)
                if(M_anglenew(i,j)==0)
                {
                    double x1=cite.point_approximation[i].point_X;
                    double x2=cite.point_approximation[j].point_X;
                    double y1=cite.point_approximation[i].point_Y;
                    double y2=cite.point_approximation[j].point_Y;
                    Z=atan((y2-y1)/(x2-x1));
                    //象限判断
                    if((y2<y1)&&(x2>x1))
                        Z+=2*M_PI;
                    else if(x2<x1)
                        Z+=M_PI;
                }

            for(int j=0;j<cite.get_pointNumUnknown()+cite.get_pointNumKnown();j++)
            {
                if(i==j||(M_anglenew(i,j)==1))
                    continue;
                //m代表任意两个点之间存在连接的个数
                ++m;
                //系数矩阵必要的前置计算
                double T=0;
                double D=0;
                double a=0;
                double b=0;
                double x1=cite.point_approximation[i].point_X;
                double x2=cite.point_approximation[j].point_X;
                double y1=cite.point_approximation[i].point_Y;
                double y2=cite.point_approximation[j].point_Y;

                B_angle(m,i+cite.get_pointNumUnknown()*2) = -1;
                T =atan2(y2-y1,x2-x1);
                D = sqrt((y2-y1)*(y2-y1)+(x2-x1)*(x2-x1));
                a =ROW*sin(T)/(D*1000.0);
                b =-ROW*cos(T)/(D*1000.0);

                //归一化
                f_angle(m)=Normalization(Z-T+cite.get_Mangle()(i,j))*ROW;

                //f_angle(m)=Normalization(Z-T+cite.get_Mangle()(i,j))*ROW;

                //按测站点，找准点的已知未知来调整系数的正负
                if((i<cite.get_pointNumKnown())&&(j<cite.get_pointNumKnown()))
                {
                    continue;
                }
                else if((i<cite.get_pointNumKnown())&&(j>=cite.get_pointNumKnown()))
                {
                    B_angle(m,2*j-2*cite.get_pointNumKnown()) =-a;

                    // B_angle(m,j-cite.get_pointNumKnown()) =-a;
                    B_angle(m,2*j-2*cite.get_pointNumKnown()+1) =-b;

                    // B_angle(m,j-cite.get_pointNumKnown()+cite.get_pointNumUnknown) =-a;
                }
                else if((i>=cite.get_pointNumKnown())&&(j<cite.get_pointNumKnown()))
                {
                    B_angle(m,2*i-2*cite.get_pointNumKnown()) =a;
                    B_angle(m,2*i-2*cite.get_pointNumKnown()+1) =b;
                }
                else
                {
                    B_angle(m,2*i-2*cite.get_pointNumKnown()) =a;
                    B_angle(m,2*i-2*cite.get_pointNumKnown()+1) =b;
                    B_angle(m,2*j-2*cite.get_pointNumKnown()) =-a;
                    B_angle(m,2*j-2*cite.get_pointNumKnown()+1) =-b;
                }
            }
        }
        double k=-1;
        for(int i=0;i<cite.get_pointNumUnknown()+cite.get_pointNumKnown();i++)
            for(int j=i;j<cite.get_pointNumUnknown()+cite.get_pointNumKnown();j++)
            {
                //系数矩阵必要的前置计算
                double T=0;
                double S=0;

                double x1=cite.point_approximation[i].point_X;
                double x2=cite.point_approximation[j].point_X;
                double y1=cite.point_approximation[i].point_Y;
                double y2=cite.point_approximation[j].point_Y;

                if(((!M_edgenew(i,j)))||(M_edgenew(i,j)==1))
                    continue;
                else
                {
                    ++k;


                    T =atan((y2-y1)/(x2-x1));
                    S =sqrt((y2-y1)*(y2-y1)+(x2-x1)*(x2-x1));

                    f_edge(k)=(M_edgenew(i,j)-S)*1000;

                    //根据已知点和未知点来分配系数的正负
                    if((i<cite.get_pointNumKnown())&&(j<cite.get_pointNumKnown()))
                    {
                        continue;
                    }
                    else if((i<cite.get_pointNumKnown())&&(j>=cite.get_pointNumKnown()))
                    {
                        B_edge(k,2*j-2*cite.get_pointNumKnown()) = cos(T);
                        B_edge(k,2*j-2*cite.get_pointNumKnown()+1) = sin(T);
                    }
                    else if((i>=cite.get_pointNumKnown())&&(j<cite.get_pointNumKnown()))
                    {
                        B_edge(k,2*i-2*cite.get_pointNumKnown()) = -cos(T);
                        B_edge(k,2*i-2*cite.get_pointNumKnown()+1) = -sin(T);
                    }
                    else
                    {
                        B_edge(k,2*i-2*cite.get_pointNumKnown()) = -cos(T);
                        B_edge(k,2*i-2*cite.get_pointNumKnown()+1) = -sin(T);
                        B_edge(k,2*j-2*cite.get_pointNumKnown()) = cos(T);
                        B_edge(k,2*j-2*cite.get_pointNumKnown()+1) = sin(T);
                    }
                }
            }


        //将角，边的系数、常数项矩阵组合
        for(int i=0;i<cite.get_angleNum()+cite.get_triedgeNum();i++)
            if(i<cite.get_angleNum())
            {
                Coefficient.row(i) = B_angle.row(i);
                Constant(i)=f_angle(i);
            }
            else
            {
                Coefficient.row(i) = B_edge.row(i-cite.get_angleNum());
                Constant(i)=f_edge(i-cite.get_angleNum());
            }

        cout<<Coefficient<<endl;
        //三次迭代
        Nbb=Coefficient.t()*P*Coefficient;
        if(det(Nbb)==0)
        {
            QMessageBox::information(nullptr,"","Nbb为奇异矩阵，建议关闭程序后再尝试");
            return 0;
        }
        dx = inv(Nbb)*Coefficient.t()*P*Constant;
        yy--;
    }
    V = Coefficient*dx-Constant;

    //更新各坐标值，存储在point中
    for(int i=0;i<cite.get_pointNumUnknown()+cite.get_pointNumKnown();i++)
    {
        point[i].point_X = cite.point_approximation[i].point_X+dx(i)/1000.0;
        point[i].point_Y = cite.point_approximation[i].point_Y+dx(i)/1000.0;
        point[i].point_name = cite.point_approximation[i].point_name;
        point[i].status = cite.point_approximation[i].status;
    }

    //更新角度，边长观测值
    int l=-1,b=0;
    for(int i=0;i<cite.get_pointNumUnknown()+cite.get_pointNumKnown();i++)
        for(int j=0;j<cite.get_pointNumUnknown()+cite.get_pointNumKnown();j++)
        {
            if(!(M_anglenew(i,j)-1))
                continue;
            if((M_anglenew(i,j)-1))
            {
                l++;
                if(!M_anglenew(i,j))
                {
                    M_anglenew(i,j)+=V(l)/ROW;
                }
                if(M_edgenew(i,j)&&(i<j))
                {
                    M_anglenew(i,j)+=V(b+cite.get_angleNum())/1000.0;
                    b++;
                }
            }
        }

    return true;
}

bool Calculate::Accuracy_assess(Data_storage& cite)
{
    if(!calculate_approximation)
    {
        QMessageBox::warning(nullptr,"warning","请先进行坐标概算！");
        return false;
    }

    //协因数矩阵
    mat QQ = inv(Nbb);
    //去协因数矩阵的对角元素即Qx和Qy
    mat Q = diagvec(QQ);
    //初始化xx,yy,xy,之间的协因数矩阵
    mat Qx=zeros<vec>(cite.get_pointNumUnknown());
    mat Qy=zeros<vec>(cite.get_pointNumUnknown());
    mat Qxy=zeros<vec>(cite.get_pointNumUnknown());
    mat Qf=diagvec(Coefficient*inv(Nbb)*Coefficient.t());
    //x,y点位误差
    Xerror = zeros<vec>(cite.get_pointNumUnknown());
    Yerror = zeros<vec>(cite.get_pointNumUnknown());
    //中误差
    miderror = sqrt(V.t()*P*V/(cite.get_angleNum()+cite.get_triedgeNum()-cite.get_pointNumUnknown()*2-cite.get_baseline()));
    //观测值误差
    obserror = miderror(0)*sqrt(Qf);
    for(int i=0;i<cite.get_pointNumUnknown();i++)
    {
        Qx(i) = Q(2*i);
        Qy(i) = Q(2*i+1);
        Xerror(i) = sqrt(Q(2*i))*miderror(0);
        Yerror(i) = sqrt(Q(2*i+1))*miderror(0);
        Qxy(i) =QQ(2*i,2*i+1);
    }
    //点位误差
    Perror = sqrt(Xerror%Xerror+Yerror%Yerror);

    //长半径角度，长半径，短半径
    qq=zeros<mat>(cite.get_pointNumUnknown());
    E_long = zeros<mat>(cite.get_pointNumUnknown());
    E_short = zeros<mat>(cite.get_pointNumUnknown());

    //计算长半径角度
    for(int i=0;i<cite.get_pointNumUnknown();i++)
    {
        qq(i)=0.5*atan2(2*Qxy(i),(Qx(i)-Qy(i)));
    }
    for(int i=0;i<cite.get_pointNumUnknown();i++)
        while(qq(i)<0)
            qq(i)+=M_PI;
    for(int i=0;i<cite.get_pointNumUnknown();i++)
    {
        E_long(i)=miderror(0)*sqrt(abs(Qx(i)+Qy(i)*tan(qq(i))));
        E_short(i)=miderror(0)*sqrt(abs(Qx(i)+Qy(i)*tan(qq(i)+0.5*M_PI)));
        if(E_long(i)<E_short(i))
        {
            double shift=E_long(i);
            E_long(i)=E_short(i);
            E_short(i)=shift;
        }
        if(E_short(i)<1)
            E_short(i)*=3;
    }

    accuracy_assess = true;
    return true;
}
