#include "coorditem.h"

#include <QPainter>

const int axisWidth = 3, cutsWidth = 1, borderWidth = 1, cutsLength = 5, pointSize = 3, vectorWidth = 3;
const double graphStep = 0.2, arrowCoeff = 0.1;

const int stdScale = 10;

Vector fixedToFree(FixedVector v) { return v.p2 - v.p1; }
FixedVector freeToFixed(Vector v, Vector start) { return {start, start + v}; }

Vector Vector::operator+(Vector p2) { return {this->x + p2.x, this->y + p2.y}; }
Vector Vector::operator-(Vector p2) { return {this->x - p2.x, this->y - p2.y}; }
 Vector Vector::operator*(double a) { return {x * a, y * a}; }

PlaneItem::PlaneItem()
{
    points = std::vector<Vector>();
    scale = stdScale;
}

QRectF PlaneItem::boundingRect() const
{
    return QRectF(-width / 2 - 1, -height / 2 - 1, width + 2, height + 2);
}

void PlaneItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->save();
    painter->setPen(QPen(QBrush(Qt::black), axisWidth));
    painter->setBrush(Qt::transparent);

    painter->drawLine(-width / 2, -centre.y, width / 2, -centre.y);
    painter->drawLine(centre.x, height / 2, centre.x, -height / 2);

    painter->setPen(QPen(QBrush(Qt::black), borderWidth));
    painter->drawRect(-width / 2, -height / 2, width, height);

    painter->setPen(QPen(QBrush(Qt::black), cutsWidth));
    double xFirstCut = std::ceil(objectToPlaneCoord({-width / 2, 0}).x);
    for(int x = planeToObjectCoord({xFirstCut, 0}).x; x < width / 2; x += scale)
        painter->drawLine(x, -centre.y - cutsLength, x, -centre.y + cutsLength);
    double yFirstCut = std::ceil(objectToPlaneCoord({0, -height / 2}).y);
    for(int y = planeToObjectCoord({0, yFirstCut}).y; y < height / 2; y += scale)
        painter->drawLine(centre.x - cutsLength, -y, centre.x + cutsLength, -y);

    painter->setPen(QPen(QBrush(Qt::black), pointSize));
    for (Vector point: points)
    {
        IntVector objectPoint = planeToObjectCoord(point);
        if (inRect(objectPoint))
            painter->drawPoint(objectPoint.x, -objectPoint.y);
    }

    painter->setPen(QPen(QBrush(Qt::black), vectorWidth));
    for (FixedVector v: vectors)
        paintVector(v, painter);

    painter->restore();
}

FixedVector rotateV(FixedVector v, double angle)
{
    Vector pAdjust = v.p2 - v.p1;

    double sinA = std::sin(angle), cosA = std::cos(angle);
    Vector newAdjust = {pAdjust.x * cosA - pAdjust.y * sinA, pAdjust.x * sinA + pAdjust.y * cosA};
    return {v.p1, v.p1 + newAdjust};
}

void PlaneItem::paintLine(FixedVector v, QPainter *painter)
{
    IntVector p1 = planeToObjectCoord(v.p1), p2 = planeToObjectCoord(v.p2);
    painter->drawLine(p1.x, -p1.y, p2.x, -p2.y);
}

void PlaneItem::paintVector(FixedVector v, QPainter *painter)
{
    IntVector p1 = planeToObjectCoord(v.p1), p2 = planeToObjectCoord(v.p2);
    painter->drawLine(p1.x, -p1.y, p2.x, -p2.y);

    Vector vec = fixedToFree(v);
    Vector ort1 = {vec.y, -vec.x}, ort2 = {-vec.y, vec.x};
    Vector e1 = (ort1 - vec) * arrowCoeff, e2 = (ort2 - vec) * arrowCoeff;
    IntVector e1Int = planeToObjectCoord(v.p2 + e1), e2Int = planeToObjectCoord(v.p2 + e2);

    QPolygon polygon;
    polygon << QPoint(p2.x, -p2.y) << QPoint(e1Int.x, -e1Int.y) << QPoint(e2Int.x, -e2Int.y);
    painter->setBrush(Qt::black);
    painter->drawPolygon(polygon);
    painter->setBrush(Qt::transparent);
}

void PlaneItem::setPosition(IntVector lftUp, IntVector rgtDown)
{
    this->lftUp = lftUp;
    this->rgtDown = rgtDown;

    width = rgtDown.x - lftUp.x;
    height = lftUp.y - rgtDown.y;

    int centreX = (lftUp.x + rgtDown.x) / 2, centreY = (lftUp.y + rgtDown.y) / 2;
    setPos(centreX, -centreY);
}
void PlaneItem::setCentre(IntVector centre) { this->centre = centre; }

void PlaneItem::setScale(int scale) { this->scale = scale; }

bool PlaneItem::inRect(IntVector point)
{
    return point.x > -width / 2 && point.x < width / 2 && point.y > -height / 2 && point.y < height / 2;
}

IntVector PlaneItem::planeToObjectCoord(Vector coord)
{
    IntVector objectCoord;
    objectCoord.x = coord.x * scale + centre.x;
    objectCoord.y = coord.y * scale + centre.y;
    return objectCoord;
}

Vector PlaneItem::objectToPlaneCoord(IntVector coord)
{
    Vector planeCoord;
    planeCoord.x = (coord.x - centre.x) * 1.0 / scale;
    planeCoord.y = (coord.y - centre.y) * 1.0 / scale;
    return planeCoord;
}

void PlaneItem::addPoint(Vector point)
{
    points.push_back(point);
}

void PlaneItem::drawPoint(Vector point)
{
    points.push_back(point);
    update();
}

std::vector<FixedVector>::iterator PlaneItem::drawVector(Vector p1, Vector p2)
{
    vectors.push_back({p1, p2});
    update();
    return vectors.end() - 1;
}

void PlaneItem::rotateVector(std::vector<FixedVector>::iterator vector, int degrees)
{
    *vector = rotateV(*vector, degrees * 3.14 / 180);
    update();
}

void PlaneItem::drawGraph(double (*function)(double))
{
    double xStart = objectToPlaneCoord({-width / 2, 0}).x, xEnd = objectToPlaneCoord({width / 2, 0}).x;

    for (double x = xStart; x < xEnd; x += graphStep)
        addPoint({x, function(x)});

    update();
}
