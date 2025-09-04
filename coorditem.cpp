#include "coorditem.h"

#include <QPainter>

const int axisWidth = 3, cutsWidth = 1, borderWidth = 1, cutsLength = 5, pointSize = 3, vectorWidth = 3;
double graphStep = 0.2;

const int stdScale = 10;

Point Point::operator+(Point p2)
{
    return {this->x + p2.x, this->y + p2.y};
}
Point Point::operator-(Point p2)
{
    return {this->x - p2.x, this->y - p2.y};
}

PlaneItem::PlaneItem()
{
    points = std::vector<Point>();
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
    for (Point point: points)
    {
        IntPoint objectPoint = planeToObjectCoord(point);
        if (inRect(objectPoint))
            painter->drawPoint(objectPoint.x, -objectPoint.y);
    }

    painter->setPen(QPen(QBrush(Qt::black), vectorWidth));
    for (Vector v: vectors)
    {
        IntPoint p1 = planeToObjectCoord(v.p1), p2 = planeToObjectCoord(v.p2);
        painter->drawLine(p1.x, -p1.y, p2.x, -p2.y);
        painter->drawEllipse(p2.x, -p2.y, 5, 5);
    }

    painter->restore();
}

void PlaneItem::setPosition(IntPoint lftUp, IntPoint rgtDown)
{
    this->lftUp = lftUp;
    this->rgtDown = rgtDown;

    width = rgtDown.x - lftUp.x;
    height = lftUp.y - rgtDown.y;

    int centreX = (lftUp.x + rgtDown.x) / 2, centreY = (lftUp.y + rgtDown.y) / 2;
    setPos(centreX, -centreY);
}
void PlaneItem::setCentre(IntPoint centre) { this->centre = centre; }

void PlaneItem::setScale(int scale) { this->scale = scale; }

bool PlaneItem::inRect(IntPoint point)
{
    return point.x > -width / 2 && point.x < width / 2 && point.y > -height / 2 && point.y < height / 2;
}

IntPoint PlaneItem::planeToObjectCoord(Point coord)
{
    IntPoint objectCoord;
    objectCoord.x = coord.x * scale + centre.x;
    objectCoord.y = coord.y * scale + centre.y;
    return objectCoord;
}

Point PlaneItem::objectToPlaneCoord(IntPoint coord)
{
    Point planeCoord;
    planeCoord.x = (coord.x - centre.x) * 1.0 / scale;
    planeCoord.y = (coord.y - centre.y) * 1.0 / scale;
    return planeCoord;
}

void PlaneItem::addPoint(Point point)
{
    points.push_back(point);
}

void PlaneItem::drawPoint(Point point)
{
    points.push_back(point);
    update();
}

std::vector<Vector>::iterator PlaneItem::drawVector(Point p1, Point p2)
{
    vectors.push_back({p1, p2});
    update();
    return vectors.end() - 1;
}

void PlaneItem::rotateVector(std::vector<Vector>::iterator vector, int degrees)
{
    Vector v = *vector;
    Point pAdjust = v.p2 - v.p1;
    double angle = degrees * 3.14l / 180;

    double sinA = std::sin(angle), cosA = std::cos(angle);
    Point newAdjust = {pAdjust.x * cosA - pAdjust.y * sinA, pAdjust.x * sinA + pAdjust.y * cosA};
    *vector = {v.p1, v.p1 + newAdjust};

    update();
}

void PlaneItem::drawGraph(double (*function)(double))
{
    double xStart = objectToPlaneCoord({-width / 2, 0}).x, xEnd = objectToPlaneCoord({width / 2, 0}).x;
    for (double x = xStart; x < xEnd; x += graphStep)
    {
        addPoint({x, function(x)});
    }
    update();
}
