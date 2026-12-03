#include "zeichenflaeche.h"
#include <QtMath>       // qCos, qSin, M_PI

Zeichenflaeche::Zeichenflaeche(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(400, 300);
}

void Zeichenflaeche::setForm(const QString &form)
{
    m_form = form;
    update();           // -> Qt ruft gleich paintEvent() auf
}

void Zeichenflaeche::setEcken(int ecken)
{
    m_ecken = ecken;
    update();
}

// ================== paintEvent: hier passiert das Zeichnen ==================
void Zeichenflaeche::paintEvent(QPaintEvent *)
{
    QPainter p(this);                              // auf DIESES Widget zeichnen
    p.setRenderHint(QPainter::Antialiasing);       // glatte Kanten
    p.fillRect(rect(), Qt::white);                 // weisser Hintergrund

    p.setPen(QPen(Qt::black, 2));                  // Pen   = Umriss (Farbe, Dicke)
    p.setBrush(QColor(100, 170, 240));             // Brush = Fuellfarbe

    if (m_form != "Alle") {
        // eine Form gross in der Mitte
        QRectF bereich = rect().adjusted(40, 40, -40, -40);
        zeichneForm(p, m_form, bereich);
        return;
    }

    // "Alle": alle Formen in einem Raster 4 x 3
    QStringList formen = {"Rechteck", "Quadrat", "Kreis", "Ellipse",
                          "Dreieck", "Trapez", "Parallelogramm", "Raute",
                          "Sechseck", "Polygon", "Stern"};
    int spalten = 4, zeilen = 3;
    double w = width()  / double(spalten);
    double h = height() / double(zeilen);

    for (int i = 0; i < formen.size(); i++) {
        int sp = i % spalten;           // Spalte
        int ze = i / spalten;           // Zeile
        QRectF zelle(sp * w, ze * h, w, h);

        // Form zeichnen (oben in der Zelle), Platz fuer den Namen lassen
        zeichneForm(p, formen[i], zelle.adjusted(15, 10, -15, -30));

        // Name darunter
        p.drawText(QRectF(zelle.left(), zelle.bottom() - 25, w, 20),
                   Qt::AlignCenter, formen[i]);
    }
}

// ================== die einzelnen Formen ==================
void Zeichenflaeche::zeichneForm(QPainter &p, const QString &form, QRectF b)
{
    // b = Bereich, in den die Form passen muss
    QPointF mitte = b.center();
    double radius = qMin(b.width(), b.height()) / 2;   // passt sicher hinein

    if (form == "Rechteck") {
        // x, y, Breite, Hoehe
        p.drawRect(QRectF(b.left(), mitte.y() - radius * 0.6, b.width(), radius * 1.2));
    }
    else if (form == "Quadrat") {
        // Quadrat = Rechteck mit gleich langen Seiten
        p.drawRect(QRectF(mitte.x() - radius, mitte.y() - radius, 2 * radius, 2 * radius));
    }
    else if (form == "Kreis") {
        // Mittelpunkt, Radius x, Radius y (gleich = Kreis)
        p.drawEllipse(mitte, radius, radius);
    }
    else if (form == "Ellipse") {
        // Radius x und y verschieden
        p.drawEllipse(mitte, b.width() / 2, radius * 0.6);
    }
    else if (form == "Dreieck") {
        QPolygonF d;
        d << QPointF(mitte.x(), b.top())                // Spitze oben
          << QPointF(b.right(), b.bottom())             // rechts unten
          << QPointF(b.left(),  b.bottom());            // links unten
        p.drawPolygon(d);
    }
    else if (form == "Trapez") {
        // oben kuerzer als unten
        double einzug = b.width() * 0.25;
        QPolygonF t;
        t << QPointF(b.left() + einzug,  b.top() + b.height() * 0.2)
          << QPointF(b.right() - einzug, b.top() + b.height() * 0.2)
          << QPointF(b.right(),          b.bottom() - b.height() * 0.2)
          << QPointF(b.left(),           b.bottom() - b.height() * 0.2);
        p.drawPolygon(t);
    }
    else if (form == "Parallelogramm") {
        // oben und unten gleich lang, aber verschoben
        double versatz = b.width() * 0.25;
        QPolygonF pa;
        pa << QPointF(b.left() + versatz, b.top() + b.height() * 0.2)
           << QPointF(b.right(),          b.top() + b.height() * 0.2)
           << QPointF(b.right() - versatz, b.bottom() - b.height() * 0.2)
           << QPointF(b.left(),            b.bottom() - b.height() * 0.2);
        p.drawPolygon(pa);
    }
    else if (form == "Raute") {
        // 4 gleich lange Seiten: oben, rechts, unten, links
        QPolygonF r;
        r << QPointF(mitte.x(), b.top())
          << QPointF(mitte.x() + radius * 0.7, mitte.y())
          << QPointF(mitte.x(), b.bottom())
          << QPointF(mitte.x() - radius * 0.7, mitte.y());
        p.drawPolygon(r);
    }
    else if (form == "Sechseck") {
        p.drawPolygon(regelmaessigesPolygon(mitte, radius, 6));
    }
    else if (form == "Polygon") {
        p.drawPolygon(regelmaessigesPolygon(mitte, radius, m_ecken));
    }
    else if (form == "Stern") {
        p.setBrush(QColor(250, 210, 50));                    // gelb
        p.drawPolygon(stern(mitte, radius, radius * 0.45, m_ecken));
        p.setBrush(QColor(100, 170, 240));                   // Farbe zuruecksetzen
    }
}

/*
 * Regelmaessiges Polygon: alle Ecken liegen auf einem Kreis.
 * Ecke i liegt beim Winkel  i * 360 / ecken  Grad.
 *   x = mitte.x + radius * cos(winkel)
 *   y = mitte.y + radius * sin(winkel)
 * Start bei -90 Grad -> erste Ecke zeigt nach OBEN.
 * (Winkel in RADIANT: Grad * PI / 180)
 */
QPolygonF Zeichenflaeche::regelmaessigesPolygon(QPointF mitte, double radius, int ecken)
{
    QPolygonF poly;
    for (int i = 0; i < ecken; i++) {
        double winkel = -M_PI / 2 + i * 2 * M_PI / ecken;
        poly << QPointF(mitte.x() + radius * qCos(winkel),
                        mitte.y() + radius * qSin(winkel));
    }
    return poly;
}

/*
 * Stern: abwechselnd ein Punkt AUSSEN (Spitze) und ein Punkt INNEN (Einbuchtung)
 * -> doppelt so viele Punkte wie Zacken, Winkelschritt = 180 / zacken Grad
 */
QPolygonF Zeichenflaeche::stern(QPointF mitte, double rAussen, double rInnen, int zacken)
{
    QPolygonF poly;
    for (int i = 0; i < 2 * zacken; i++) {
        double r = (i % 2 == 0) ? rAussen : rInnen;          // gerade = aussen
        double winkel = -M_PI / 2 + i * M_PI / zacken;
        poly << QPointF(mitte.x() + r * qCos(winkel),
                        mitte.y() + r * qSin(winkel));
    }
    return poly;
}
