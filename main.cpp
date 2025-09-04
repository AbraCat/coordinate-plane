#include "mainwindow.h"

#include <QApplication>
#include <QTimer>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;

    PlaneItem* plane1 = w.addPlane({-500, 500}, {0, 0});
    plane1->setCentre({-100, -100});

    plane1->drawPoint({3, 3});
    plane1->drawGraph(std::sin);
    std::vector<Vector>::iterator v1 = plane1->drawVector({0, 0}, {20, 10});

    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, plane1, [plane1, v1]{plane1->rotateVector(v1, 5); });
    timer.start(1000);

    PlaneItem* plane2 = w.addPlane({50, 200}, {250, 0});

    w.show();
    return a.exec();
}
