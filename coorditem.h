#ifndef COORDITEM_H
#define COORDITEM_H

#include <QGraphicsObject>

struct IntVector
{
    int x, y;
};

struct Vector
{
    double x, y;
    Vector operator+(Vector p2);
    Vector operator-(Vector p2);
    Vector operator*(double a);
};

struct FixedVector
{
    Vector p1, p2;
};

Vector fixedToFree(FixedVector v);
FixedVector freeToFixed(Vector v, Vector start);
FixedVector rotateV(FixedVector v, double angle);

class PlaneItem : public QGraphicsObject
{
public:
    PlaneItem();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    void setPosition(IntVector lftUp, IntVector rgtDown);
    void setCentre(IntVector centre);
    void setScale(int pixPerUnit);

    IntVector planeToObjectCoord(Vector coord);
    Vector objectToPlaneCoord(IntVector coord);

    bool inRect(IntVector point);
    void addPoint(Vector point);

    void paintVector(FixedVector v, QPainter *painter);
    void paintLine(FixedVector v, QPainter *painter);

public:
    void drawPoint(Vector point);
    void drawGraph(double (*function)(double));

    std::vector<FixedVector>::iterator drawVector(Vector p1, Vector p2);
    void rotateVector(std::vector<FixedVector>::iterator vector, int degrees);

private:
    IntVector lftUp, rgtDown, centre;
    int scale, width, height;
    std::vector<Vector> points;
    std::vector<FixedVector> vectors;
};

#endif // COORDITEM_H
