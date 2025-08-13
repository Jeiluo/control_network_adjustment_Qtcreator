#include "control_network_adjustment.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    control_network_adjustment w;
    w.show();

    return a.exec();
}

