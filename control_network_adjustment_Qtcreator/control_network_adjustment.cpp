#include "control_network_adjustment.h"
#include "ui_control_network_adjustment.h"

control_network_adjustment::control_network_adjustment(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::control_network_adjustment)
{
    ui->setupUi(this);
//*************设置窗口大小和名字***************
    this->setMinimumSize(1600, 1000);
    this->setWindowTitle("易平差2025");
    // 设置全局样式表
    QString globalStyle = R"(
    * {font-family: 'Microsoft YaHei';font-size: 10pt;}
    QWidget {background-color: #F5F7FA;color: #333333;})";
    qApp->setStyleSheet(globalStyle);

//****************菜单设置*********************
    //创建菜单栏
    QMenuBar* menubar = menuBar();
    this->setMenuBar(menubar);

    //添加菜单
    menu1=new QMenu("File");
    menu2=new QMenu("Edit");
    menu3=new QMenu("Layer");
    menu4=new QMenu("Save");
    menu5=new QMenu("Zoom");
    menubar->addMenu(menu1);
    menubar->addMenu(menu2);
    menubar->addMenu(menu3);
    menubar->addMenu(menu4);
    menubar->addMenu(menu5);

    // 创建菜单项目并添加快捷键
    //文件打开
    act1 = new QAction("open");
    act1->setShortcut(QKeySequence::Open);  // Ctrl+O
    menu1->addAction(act1);

    //按钮之间的分割线
    menu1->addSeparator();

    //数据清除
    act2 = new QAction("clear");
    act2->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_L));  // Ctrl+L
    act2->setEnabled(false);
    menu1->addAction(act2);

    menu1->addSeparator();

    //程序关闭
    act3 = new QAction("close");
    act3->setShortcut(QKeySequence::Close);  // Ctrl+W 或 Ctrl+F4
    menu1->addAction(act3);

    //画图
    act4 = new QAction("Diagram");
    act4->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_D));  // Ctrl+D
    act4->setEnabled(false);
    menu3->addAction(act4);
    menu3->addSeparator();

    //坐标概算
    act5 = new QAction("estimate");
    act5->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_E));  // Ctrl+E
    act5->setEnabled(false);
    menu2->addAction(act5);

    menu2->addSeparator();

    //坐标平差
    act6 = new QAction("adjustment");
    act6->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_A));  // Ctrl+A
    act6->setEnabled(false);
    menu2->addAction(act6);

    //生成报告
    act7 = new QAction("report");
    act7->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_R));  // Ctrl+R
    act7->setEnabled(false);
    menu4->addAction(act7);

    menu4->addSeparator();

    //保存图像
    act8 = new QAction("photo");
    act8->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_P));  // Ctrl+P
    act8->setEnabled(false);
    menu4->addAction(act8);

    act9 = new QAction("layer");
    act9->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_M));
    act9->setEnabled(false);
    menu3->addAction(act9);

    act10 = new QAction("enlarge");
    act10->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_1));
    menu5->addAction(act10);
    menu5->addSeparator();

    act11 = new QAction("shrink");
    act11->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_2));
    menu5->addAction(act11);

//**********************表格tableview设置************************
    // 创建tableview
    model = new QStandardItemModel(this);
    model->setRowCount(30);//行距
    model->setColumnCount(8);//列距
    model->setHorizontalHeaderLabels({"设站点", "坐标(m)", "平差坐标(m)","照准点","坐标(m)","平差坐标(m)","角度(dms)","边长(m)"});
    for (int row = 0; row < 1; ++row)
    {
        model->setItem(2*row, 0, new QStandardItem(QString("示例：DB12")));
        model->setItem(2*row+1,0,new QStandardItem(QString("")));
        model->setItem(2*row, 1, new QStandardItem(QString("32645.11")));
        model->setItem(2*row+1, 1, new QStandardItem(QString("4263.77")));
        model->setItem(2*row, 2, new QStandardItem(QString("照准点")));
    }

    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->setGeometry(0, 0, width()-800, height()-20);
    ui->tableView->setModel(model);
    //设置tableview的背景效果
    ui->tableView->setStyleSheet(
        "QTableView {"
        "    border: 1px solid #D3D3D3;"
        "    background-color: #FFFFFF;"
        "    gridline-color: #E0E0E0;"
        "    selection-background-color: #4CAF50;"
        "    selection-color: white;"
        "}"
        "QHeaderView::section {"
        "    background-color: #F5F5F5;"
        "    padding: 5px;"
        "    border: 1px solid #D3D3D3;"
        "    font-weight: bold;"
        "}"
        "QTableView::item {"
        "    padding: 5px;"
        "}");
    //交替行颜色
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->setStyleSheet(
        "QTableView {"
        "    alternate-background-color: #F9F9F9;"
        "}"
        );
    ui->tableView->setStyleSheet(
        "QTableView::item:hover {"
        "    background-color: #E3F2FD;"
        "}"
        );
    //美化滚动条
    ui->tableView->setStyleSheet(
        "QScrollBar:vertical {"
        "    width: 12px;"
        "    background: #F5F5F5;"
        "}"
        "QScrollBar::handle:vertical {"
        "    background: #C1C1C1;"
        "    min-height: 20px;"
        "    border-radius: 6px;"
        "}"
        );

    //创建graphicsview的场景
    QGraphicsScene *scene = new QGraphicsScene(this);
    ui->graphicsView->setGeometry(width()-800, 0, width()-800, height()-200);
    ui->graphicsView->setScene(scene);
    ui->graphicsView->setStyleSheet(
        "QGraphicsView {"
        "    border: 1px solid #D3D3D3;"
        "    background-color: #FFFFFF;"
        "}"
        );
    // 启用抗锯齿
    ui->graphicsView->setRenderHints(
        QPainter::Antialiasing |
        QPainter::SmoothPixmapTransform |
        QPainter::TextAntialiasing
        );
    // 设置高质量渲染
    ui->graphicsView->setOptimizationFlag(QGraphicsView::DontAdjustForAntialiasing, false);
    ui->graphicsView->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);

//***********************************************************************
    //各活动与菜单按钮建立连接
    connect(act1, &QAction::triggered, this, &control_network_adjustment::onOpen);
    connect(act2, &QAction::triggered, this, &control_network_adjustment::onClear);
    connect(act3, &QAction::triggered, this, &control_network_adjustment::onClose);
    connect(act4, &QAction::triggered, this, &control_network_adjustment::onDiagram);
    connect(act5, &QAction::triggered, this, &control_network_adjustment::onEstimate);
    connect(act6, &QAction::triggered, this, &control_network_adjustment::onAdjustment);
    connect(act7, &QAction::triggered, this, &control_network_adjustment::onReport);
    connect(act8, &QAction::triggered, this, &control_network_adjustment::onPhoto);
    connect(act9, &QAction::triggered, this, &control_network_adjustment::onLayer);
    connect(act10,&QAction::triggered,this,  &control_network_adjustment::onEnlarge);
    connect(act11 ,&QAction::triggered ,this, &control_network_adjustment::onShrink);
}

control_network_adjustment::~control_network_adjustment()
{
    delete ui;
}

#define THRESHOLD 1e-6
#define ROW 206264.80624709

void control_network_adjustment::revive()
{
    Data_storage citeNew;
    Calculate obNew;
    cite = citeNew;
    ob=obNew;
}

void control_network_adjustment::onOpen()
{
    revive();
    if(diagram||open)
    {
        QMessageBox::information(nullptr,"","建议先清除数据再读取");
        return;
    }
    //文件读取
    cite.Read_file();
    if(!cite.get_readFile())
        QMessageBox::information(nullptr,"提醒","请重新选择");
    else
    {
        cite.Data_classification();
        //tableview行列设置
        QStandardItemModel *model = new QStandardItemModel(this);
        model->setRowCount(2*cite.get_angleNum());
        model->setColumnCount(8);
        model->setHorizontalHeaderLabels({"设站点", "坐标(m)", "平差坐标(m)","照准点","坐标(m)","平差坐标(m)","角度(dms)","边长(m)"});
        int row=0;
        for(int i=0;i<cite.get_pointNumUnknown()+cite.get_pointNumKnown();i++)
            for(int j=0;j<cite.get_pointNumUnknown()+cite.get_pointNumKnown();j++)
                if(!(cite.get_Mangle()(i,j)==1))
                {
                    model->setItem(2*row, 0, new QStandardItem(QString(cite.point_approximation[i].point_name)));
                    model->setItem(2*row, 3, new QStandardItem(QString(cite.point_approximation[j].point_name)));
                    model->setItem(2*row, 6, new QStandardItem(QString::number(cite.rad2dms(cite.get_Mangle()(i,j)),'d',4)));
                    if(cite.get_Medge()(i,j))
                        model->setItem(2*row, 7, new QStandardItem(QString::number(cite.get_Medge()(i,j),'d',6)));
                    if(cite.point_approximation[i].status)
                    {
                        model->setItem(2*row, 1, new QStandardItem(QString::number(cite.point_approximation[i].point_X,'d',6)));
                        model->setItem(2*row+1, 1, new QStandardItem(QString::number(cite.point_approximation[i].point_Y,'d',6)));
                    }
                    if(cite.point_approximation[j].status)
                    {
                        model->setItem(2*row, 4, new QStandardItem(QString::number(cite.point_approximation[j].point_X,'d',6)));
                        model->setItem(2*row+1, 4, new QStandardItem(QString::number(cite.point_approximation[j].point_Y,'d',6)));
                    }
                    row++;
                }

        //解除清除、概算坐标、平差的限制
        open =true;
        act2->setEnabled(true);
        act3->setEnabled(true);
        act5->setEnabled(true);
        //运用到表格
        ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tableView->setModel(model);
    }
}

void control_network_adjustment::onClear()
{
    Data_storage cite;

    QMessageBox msgBox;
    msgBox.setWindowTitle("提醒：");
    msgBox.setText("你确定要进行此操作吗？(不可撤销！)");
    msgBox.setIcon(QMessageBox::Information);
    msgBox.addButton("是", QMessageBox::ActionRole);  // 第一个按钮是"是"
    msgBox.addButton("否", QMessageBox::RejectRole); // 第二个按钮是"否"

    //确定进行数据清除
    if (!msgBox.exec())
    {
        //恢复tableview的初始化状态
        QStandardItemModel *model = new QStandardItemModel(this);
        model->clear();
        model->setRowCount(30);
        model->setColumnCount(8);
        model->setHorizontalHeaderLabels({"设站点", "坐标(m)", "平差坐标(m)","照准点","坐标(m)","平差坐标(m)","角度(dms)","边长(m)"});
        for (int row = 0; row < 1; ++row)
        {
            model->setItem(2*row, 0, new QStandardItem(QString("示例：DB12")));
            model->setItem(2*row+1,0,new QStandardItem(QString("")));
            model->setItem(2*row, 1, new QStandardItem(QString("32645.11")));
            model->setItem(2*row+1, 1, new QStandardItem(QString("4263.77")));
            model->setItem(2*row, 2, new QStandardItem(QString("照准点")));
        }
        ui->tableView->viewport()->update();
        ui->tableView->setModel(model);

        //重新将各菜单设为不可点击状态
        act2->setEnabled(false);
        act4->setEnabled(false);
        act5->setEnabled(false);
        act6->setEnabled(false);
        act7->setEnabled(false);
        act8->setEnabled(false);
        open =false;
        estimate=false;
        adjustment=false;
        diagram=false;

        //将data_storage和Calculate中函数状态设为假
        cite.set_readFile();
        cite.set_dataClassfication();
        ob.set_accracyAssess();
        ob.set_calculateApproximation();
        //清除graphicsview的内容
        QGraphicsScene* scene=ui->graphicsView->scene();
        scene->clear();
    }
    else{}
}

void control_network_adjustment::onClose()
{
    this->close();
}

void control_network_adjustment::onEstimate()
{
    ob.Calculate_approximation(cite);

    QMessageBox::information(nullptr,"","计算完毕！");
    int row=0;
    //将已经计算好的概算坐标填入表格
    for(int i=0;i<cite.get_pointNumUnknown()+cite.get_pointNumKnown();i++)
        for(int j=0;j<cite.get_pointNumUnknown()+cite.get_pointNumKnown();j++)
            if(!(cite.get_Mangle()(i,j)==1))
            {
                model->setItem(2*row, 0, new QStandardItem(QString(cite.point_approximation[i].point_name)));
                model->setItem(2*row, 3, new QStandardItem(QString(cite.point_approximation[j].point_name)));
                model->setItem(2*row, 6, new QStandardItem(QString::number(cite.rad2dms(cite.get_Mangle()(i,j)),'d',4)));
                if(cite.get_Medge()(i,j))
                    model->setItem(2*row, 7, new QStandardItem(QString::number(cite.get_Medge()(i,j),'d',6)));
                if(cite.point_approximation[i].status)
                {
                    model->setItem(2*row, 1, new QStandardItem(QString::number(cite.point_approximation[i].point_X,'d',6)));
                    model->setItem(2*row+1, 1, new QStandardItem(QString::number(cite.point_approximation[i].point_Y,'d',6)));
                }
                if(cite.point_approximation[j].status)
                {
                    model->setItem(2*row, 4, new QStandardItem(QString::number(cite.point_approximation[j].point_X,'d',6)));
                    model->setItem(2*row+1, 4, new QStandardItem(QString::number(cite.point_approximation[j].point_Y,'d',6)));
                }
                row++;
            }
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->setModel(model);

    estimate=true;
    //设置平差按钮为可点击状态
    act6->setEnabled(true);
}

void control_network_adjustment::Draw()
{
    double xmin=cite.point_approximation[0].point_X;
    double xmax=cite.point_approximation[0].point_X;
    double ymin=cite.point_approximation[0].point_Y;
    double ymax=cite.point_approximation[0].point_Y;
    for(int i=1;i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
    {
        if(xmin>cite.point_approximation[i].point_X)
            xmin=cite.point_approximation[i].point_X;
        if(ymin>cite.point_approximation[i].point_Y)
            ymin=cite.point_approximation[i].point_Y;
        if(xmax<cite.point_approximation[i].point_X)
            xmax=cite.point_approximation[i].point_X;
        if(ymax<cite.point_approximation[i].point_Y)
            ymax=cite.point_approximation[i].point_Y;
    }
    //矩形宽高
    double Pw=ymax-ymin;
    double Ph=xmax-xmin;

    scene = new QGraphicsScene(this);
    //获取graphicsview的宽高
    int width = ui->graphicsView->width();
    int height = ui->graphicsView->height();
    scene->setSceneRect(-0.1*width, -0.1*height, width, height);
    ui->graphicsView->setScene(scene);

    //由于坐标系的差异，将原点移至左下角，y轴向上
    QTransform transform;
    transform.translate(0, height);
    transform.scale(1, -1);
    ui->graphicsView->setTransform(transform);

    //计算缩放因子
    double Sx=0.8*width/Ph;
    double Sy=0.8*height/Pw;
    double r=height/100.0;

    //不同的颜色区分已知点，未知点，误差椭圆
    QPen painter_known;
    painter_known.setColor(Qt::red);
    QPen painter_unknown;
    painter_unknown.setColor(Qt::black);
    QPen painter_Error;
    painter_Error.setColor(Qt::blue);
    //已知点三角形绘制
    for(int i=0;i<cite.get_pointNumKnown();i++)
    {
        QPainterPath path;
        path.moveTo((cite.point_approximation[i].point_Y-ymin)*Sy,
                    (cite.point_approximation[i].point_X-xmin)*Sx+r);
        path.lineTo((cite.point_approximation[i].point_Y-ymin)*Sy+0.5*r,
                    (cite.point_approximation[i].point_X-xmin)*Sx);
        path.lineTo((cite.point_approximation[i].point_Y-ymin)*Sy-0.5*r,
                    (cite.point_approximation[i].point_X-xmin)*Sx);
        path.closeSubpath();
        QGraphicsPathItem* pathItem = new QGraphicsPathItem(path);
        QGraphicsTextItem* textItem = new QGraphicsTextItem(cite.point_approximation[i].point_name);
        pathItem->setPath(path);
        pathItem->setPen(painter_known);
        QTransform textTransform;
        textTransform.scale(1, -1);
        textItem->setTransform(textTransform);
        textItem->setPos
            ((cite.point_approximation[i].point_Y-ymin)*Sy-2*r,
             (cite.point_approximation[i].point_X-xmin)*Sx);
        scene->addItem(pathItem);
        scene->addItem(textItem);
    }
    //未知点圆绘制
    for(int i=cite.get_pointNumKnown();i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
    {
        QPainterPath path;
        path.addEllipse(QPointF((cite.point_approximation[i].point_Y-ymin)*Sy,
                                (cite.point_approximation[i].point_X-xmin)*Sx),0.5*r,0.5*r);
        QGraphicsPathItem* pathItem = new QGraphicsPathItem(path);
        QGraphicsTextItem* textItem = new QGraphicsTextItem(cite.point_approximation[i].point_name);
        pathItem->setPath(path);
        pathItem->setPen(painter_unknown);
        textItem->setPos
            ((cite.point_approximation[i].point_Y-ymin)*Sy-2*r,
             (cite.point_approximation[i].point_X-xmin)*Sx);
        QTransform textTransform;
        textTransform.scale(1, -1);
        textItem->setTransform(textTransform);
        scene->addItem(pathItem);
        scene->addItem(textItem);
    }
    //已知点线段与未知点线段绘制
    for(int i=0;i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
        for(int j=i+1;j<cite.get_pointNumKnown()+cite.get_pointNumUnknown();j++)
            if(cite.get_Medge()(i,j)-1)
            {
                if((i<cite.get_pointNumKnown())&&(j<cite.get_pointNumKnown()))
                {
                    QPainterPath path2;
                    path2.moveTo((cite.point_approximation[i].point_Y-ymin)*Sy-0.5*r,
                                 (cite.point_approximation[i].point_X-xmin)*Sx);
                    path2.lineTo((cite.point_approximation[j].point_Y-ymin)*Sy-0.5*r,
                                 (cite.point_approximation[j].point_X-xmin)*Sx);
                    path2.closeSubpath();
                    QGraphicsPathItem* pathItem = new QGraphicsPathItem(path2);
                    pathItem->setPath(path2);
                    pathItem->setPen(painter_known);
                    scene->addItem(pathItem);
                }
                if((i<cite.get_pointNumKnown())&&(j<cite.get_pointNumKnown()))
                {
                    QPainterPath path;
                    path.moveTo((cite.point_approximation[i].point_Y-ymin)*Sy+0.5*r,
                                (cite.point_approximation[i].point_X-xmin)*Sx);
                    path.lineTo((cite.point_approximation[j].point_Y-ymin)*Sy+0.5*r,
                                (cite.point_approximation[j].point_X-xmin)*Sx);
                    path.closeSubpath();
                    QGraphicsPathItem* pathItem = new QGraphicsPathItem(path);
                    pathItem->setPath(path);
                    pathItem->setPen(painter_known);
                    scene->addItem(pathItem);
                }
                else
                {
                    QPainterPath path;
                    path.moveTo((cite.point_approximation[i].point_Y-ymin)*Sy,
                                (cite.point_approximation[i].point_X-xmin)*Sx);
                    path.lineTo((cite.point_approximation[j].point_Y-ymin)*Sy,
                                (cite.point_approximation[j].point_X-xmin)*Sx);
                    path.closeSubpath();
                    QGraphicsPathItem* pathItem = new QGraphicsPathItem(path);
                    pathItem->setPath(path);
                    pathItem->setPen(painter_unknown);
                    scene->addItem(pathItem);
                }
            }
    //误差椭圆绘制
    for(int i=0;i<cite.get_pointNumUnknown();i++)
    {
        double x=
            (cite.point_approximation[i+cite.get_pointNumKnown()].point_Y-ymin)*Sy;
        double y=
            (cite.point_approximation[i+cite.get_pointNumKnown()].point_X-xmin)*Sx;
        QPainterPath path;
        QPainterPath path1;
        QPainterPath path2;
        path.addEllipse
            (QPointF(0,0),S*ob.get_elong()(i),S*ob.get_eshort()(i));
        //将椭圆旋转长轴对应的角度
        QTransform transform;
        transform.translate(x,y);
        transform.rotate(ob.get_qq()(i)*180.0/M_PI-90);
        path = transform.map(path);
        QGraphicsPathItem* pathItem = new QGraphicsPathItem(path);
        pathItem->setPath(path);
        pathItem->setPen(painter_Error);
        scene->addItem(pathItem);

        path1.moveTo(-S*ob.get_elong()(i),0);
        path1.lineTo(S*ob.get_elong()(i),0);
        path1.closeSubpath();

        path2.moveTo(0,-S*ob.get_eshort()(i));
        path2.lineTo(0,S*ob.get_eshort()(i));
        path2.closeSubpath();

        path1 = transform.map(path1);
        path2 = transform.map(path2);

        QGraphicsPathItem* pathItem1 = new QGraphicsPathItem(path1);
        QGraphicsPathItem* pathItem2 = new QGraphicsPathItem(path2);
        pathItem1->setPath(path1);
        pathItem1->setPen(painter_Error);
        scene->addItem(pathItem1);
        pathItem2->setPath(path2);
        pathItem2->setPen(painter_Error);
        scene->addItem(pathItem2);
    }
}

void control_network_adjustment::onDiagram()
{
    if(!adjustment)
        return;
    //寻找最小框住所有点的矩形，和左下角的坐标
    Draw();

    diagram =true;
}

void control_network_adjustment::onAdjustment()
{
    ob.Weight_determination(cite);
    ob.Error_equation(cite);
    ob.Accuracy_assess(cite);

    int row=0;
    //将平差坐标输入表格
    for(int i=0;i<cite.get_pointNumUnknown()+cite.get_pointNumKnown();i++)
        for(int j=0;j<cite.get_pointNumUnknown()+cite.get_pointNumKnown();j++)
        {
            if(!(cite.get_Mangle()(i,j)==1))
            {
                if(cite.point_approximation[i].status)
                {
                    model->setItem(2*row, 2, new QStandardItem(QString::number(cite.point_approximation[i].point_X,'d',6)));
                    model->setItem(2*row+1, 2, new QStandardItem(QString::number(cite.point_approximation[i].point_Y,'d',6)));
                }
                if(cite.point_approximation[j].status)
                {
                    model->setItem(2*row, 5, new QStandardItem(QString::number(cite.point_approximation[j].point_X,'d',6)));
                    model->setItem(2*row+1, 5, new QStandardItem(QString::number(cite.point_approximation[j].point_Y,'d',6)));
                }
                row++;
            }
        }


    //提示可以生成报告
    QMessageBox::information(nullptr,"","成功，请在save中获取报告！");
    adjustment = true;

    act4->setEnabled(true);
    act6->setEnabled(true);
    act7->setEnabled(true);
    act8->setEnabled(true);
    act9->setEnabled(true);
}

void control_network_adjustment::onReport()
{
    this->generateReport();
}

void control_network_adjustment::generateReport()
{
    // 让用户选择保存位置
    QString fileName = QFileDialog::getSaveFileName(nullptr,"保存报告",QDir::homePath() + "/report.txt",  "文本文件 (*.txt)");
    if (fileName.isEmpty())
    {
        QMessageBox::information(nullptr,"提醒","用户取消保存");
        return;
    }
    // 创建文件并写入内容
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(this, "错误", "无法创建文件");
        return;
    }

    QTextStream out(&file);
    out << "=== 控制网平差报告 ===\n";
    out << "生成时间: " << QDateTime::currentDateTime().toString() << "\n";
    out<<"******************************\n";
    out<<"中误差(mm):"<<ob.get_miderror()(0);
    out<<"******************************\n";
    out<<"控制点：\n";
    for(int i=0;i<cite.get_pointNumKnown();i++)
    {
        out<<cite.point_approximation[i].point_name<<'\t'
            <<QString::number(cite.point_approximation[i].point_X,'d',6)<<'\t'
            <<QString::number(cite.point_approximation[i].point_Y,'d',6)<<'\n';
    }
    out<<"******************************\n";
    out << "测站点~照准点~角度原始观测数据(dms)：\n";
    for(int i=0;i<cite.get_angleNum();i++)
    {
        out<<cite.get_angle()[i].angle_benchmark<<'\t'<<'\t'<<cite.get_angle()[i].angle_aimming
            <<'\t'<<'\t'<<QString::number(cite.rad2dms(cite.get_angle()[i].angle),'d',4)<<'\n';
    }
    out<<"******************************\n";
    out<<"测站点~照准点~边长原始观测数据(m):\n";
    for(int i=0;i<cite.get_triedgeNum();i++)
    {
        out<<cite.get_triedge()[i].edge_start<<'\t'<<'\t'<<cite.get_triedge()[i].edge_end<<'\t'
            <<'\t'<<QString::number(cite.get_triedge()[i].edge_length,'d',6)<<'\n';
    }
    out<<"******************************\n";
    out << "测站点~照准点~角度平差数据(dms):\n";
    for(int i=0;i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
        for(int j=0;j<cite.get_pointNumKnown()+cite.get_pointNumUnknown();j++)
            if(ob.get_Manglenew()(i,j)-1)
            {
                if(!cite.get_Mangle()(i,j))
                    out<<cite.point_approximation[i].point_name<<'\t'<<'\t'
                        <<cite.point_approximation[j].point_name<<'\t'<<'\t'
                        <<0.000000<<'\n';
                else
                    out<<cite.point_approximation[i].point_name<<'\t'<<'\t'
                        <<cite.point_approximation[j].point_name<<'\t'<<'\t'
                        <<QString::number(cite.rad2dms(ob.get_Manglenew()(i,j)),'d',6)<<'\n';
            }
    out<<"******************************\n";
    out << "测站点~照准点~边长平差数据(m):\n";
    for(int i=0;i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
        for(int j=i;j<cite.get_pointNumKnown()+cite.get_pointNumUnknown();j++)
            if((ob.get_Medgenew()(i,j)-1)&&ob.get_Medgenew()(i,j))
                out<<cite.point_approximation[i].point_name<<'\t'<<'\t'
                    <<cite.point_approximation[j].point_name<<'\t'<<'\t'
                    <<QString::number(ob.get_Medgenew()(i,j),'d',6)<<'\n';
    out<<"******************************\n";
    out << "概算坐标~~平差坐标~~点位误差(mm):\n";
    for(int i=cite.get_pointNumKnown();i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
        out<<cite.point_approximation[i].point_name<<'\t'<<'\t'
            <<QString::number(cite.point_approximation[i].point_X,'d',6)<<"/"
            <<QString::number(cite.point_approximation[i].point_Y,'d',6)<<'\t'
            <<QString::number(ob.get_point()[i].point_X,'d',6)<<"~"
            <<QString::number(ob.get_xerror()(i-cite.get_pointNumKnown()),'d',4)<<'\t'<<'\t'
            <<QString::number(ob.get_point()[i].point_Y,'d',6)<<"~"
            <<QString::number(ob.get_yerror()(i-cite.get_pointNumKnown()),'d',4)<<'\t'<<'\t'
            <<ob.get_perror()(i-cite.get_pointNumKnown())<<'\n';
    out<<"******************************\n";
    out<<"误差椭圆长半径(mm)~~短半径(mm)~~长半径角度(dms):"<<'\n';
    for(int i=cite.get_pointNumKnown();i<cite.get_pointNumKnown()+cite.get_pointNumUnknown();i++)
    {
        out<<cite.point_approximation[i].point_name<<'\t'<<'\t'
            <<ob.get_elong()(i-cite.get_pointNumKnown())<<"~"
            <<ob.get_eshort()(i-cite.get_pointNumKnown())<<"~"
            <<cite.rad2dms(ob.get_qq()(i-cite.get_pointNumKnown()))<<'\n';
    }
    file.close();
    //提示用户
    QMessageBox::information(this, "成功", "报告已保存到:\n" + fileName);
}

void control_network_adjustment::onPhoto()
{
    // 检查是否有图形可保存
    if (!diagram || !scene)
    {
        QMessageBox::warning(this, "警告", "没有可保存的图形，请先生成网络图！");
        return;
    }

    // 获取保存路径和文件名
    QString fileName =
        QFileDialog::getSaveFileName(this, "保存网络图",
            QDir::homePath() + "/control_network_diagram.png",
                "PNG 图片 (*.png);;JPEG 图片 (*.jpg *.jpeg);;BMP 图片 (*.bmp)");

    if (fileName.isEmpty())
        return;

    // 获取场景矩形并添加边距
    QRectF sceneRect = scene->itemsBoundingRect();
    sceneRect.adjust(-20, -20, 20, 20);

    // 创建QPixmap并渲染场景
    QPixmap pixmap(sceneRect.size().toSize());
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    scene->render(&painter, QRectF(), sceneRect);

    // 水平翻转
    QPixmap flippedPixmap(pixmap.size());
    flippedPixmap.fill(Qt::transparent);

    QPainter flipPainter(&flippedPixmap);
    flipPainter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    flipPainter.translate(pixmap.width(), 0);  // 移动到右侧边缘
    flipPainter.scale(-1, 1);  // 水平翻转
    flipPainter.drawPixmap(0, 0, pixmap);
    pixmap = flippedPixmap;

    // 旋转90度
    QPixmap rotatedPixmap(pixmap.height(), pixmap.width());
    rotatedPixmap.fill(Qt::transparent);

    QPainter rotatePainter(&rotatedPixmap);
    rotatePainter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    rotatePainter.translate(rotatedPixmap.width()/2, rotatedPixmap.height()/2);
    rotatePainter.rotate(90);
    rotatePainter.translate(-pixmap.height()/2, -pixmap.width()/2);
    rotatePainter.drawPixmap(0, 0, pixmap);
    pixmap = rotatedPixmap;

    // 保存图像，不同格式保存质量不同
    bool saved = false;
    if (fileName.endsWith(".png", Qt::CaseInsensitive))
        saved = pixmap.save(fileName, "PNG");
    else if (fileName.endsWith(".jpg", Qt::CaseInsensitive) || fileName.endsWith(".jpeg", Qt::CaseInsensitive))
        saved = pixmap.save(fileName, "JPEG", 95);
    else if (fileName.endsWith(".bmp", Qt::CaseInsensitive))
        saved = pixmap.save(fileName, "BMP");
    else
        saved = pixmap.save(fileName + ".png", "PNG");

    if (saved)
        QMessageBox::information(this, "成功", "图形已保存到:\n" + fileName);
    else
        QMessageBox::warning(this, "错误", "保存图片失败！");
}

void control_network_adjustment::onLayer()
{
    showInDialog();
}

void control_network_adjustment::showInDialog()
{
    QDialog *dialog = new QDialog(this);
    dialog->setWindowTitle("控制网平差图形");

    // 共享原场景
    QGraphicsView *newView = new QGraphicsView(dialog);
    newView->setScene(ui->graphicsView->scene());

    // 复制视图状态
    newView->setTransform(ui->graphicsView->transform());
    newView->setRenderHints(ui->graphicsView->renderHints());

    QVBoxLayout *layout = new QVBoxLayout(dialog);
    layout->addWidget(newView);

    dialog->resize(ui->graphicsView->size());
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->show();
}

void control_network_adjustment::onEnlarge()
{
    S++;
    Draw();
}

void control_network_adjustment::onShrink()
{
    if(S==1)
    {
        QMessageBox::information(nullptr,"","已经达到最小缩放比例");
            return;
    }
    S--;
    Draw();
}
