#ifndef COORDITEM_H
#define COORDITEM_H

#include <QGraphicsObject>

struct IntPoint
{
    int x, y;
};

struct Point
{
    double x, y;
    Point operator+(Point p2);
    Point operator-(Point p2);
};

struct Vector
{
    Point p1, p2;
};

class PlaneItem : public QGraphicsObject
{
public:
    PlaneItem();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    void setPosition(IntPoint lftUp, IntPoint rgtDown);
    void setCentre(IntPoint centre);
    void setScale(int pixPerUnit);

    bool inRect(IntPoint point);
    IntPoint planeToObjectCoord(Point coord);
    Point objectToPlaneCoord(IntPoint coord);

    void addPoint(Point point);
    void drawPoint(Point point);
    void drawGraph(double (*function)(double));

    std::vector<Vector>::iterator drawVector(Point p1, Point p2);
    void rotateVector(std::vector<Vector>::iterator vector, int degrees);
private:
    IntPoint lftUp, rgtDown, centre;
    int scale, width, height;
    std::vector<Point> points;
    std::vector<Vector> vectors;
};

#endif // COORDITEM_H
