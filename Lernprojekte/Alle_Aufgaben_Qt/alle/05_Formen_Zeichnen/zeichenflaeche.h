#ifndef ZEICHENFLAECHE_H
#define ZEICHENFLAECHE_H

#include <QWidget>
#include <QPainter>
#include <QPolygonF>

/*
 * Ein eigenes Widget, auf das wir zeichnen.
 * Trick: Wir leiten von QWidget ab und UEBERSCHREIBEN paintEvent().
 * Qt ruft paintEvent() AUTOMATISCH auf, wenn neu gezeichnet werden muss.
 * Wir selbst rufen nur update() auf -> "bitte neu zeichnen".
 */
class Zeichenflaeche : public QWidget
{
    Q_OBJECT

public:
    explicit Zeichenflaeche(QWidget *parent = nullptr);

    void setForm(const QString &form);   // welche Form soll gezeichnet werden
    void setEcken(int ecken);            // fuer Polygon und Stern

protected:
    void paintEvent(QPaintEvent *event) override;   // HIER wird gezeichnet

private:
    QString m_form = "Alle";
    int m_ecken = 5;

    void zeichneForm(QPainter &p, const QString &form, QRectF bereich);

    // Hilfsfunktionen: Punkte mit sin/cos berechnen
    static QPolygonF regelmaessigesPolygon(QPointF mitte, double radius, int ecken);
    static QPolygonF stern(QPointF mitte, double rAussen, double rInnen, int zacken);
};

#endif // ZEICHENFLAECHE_H
