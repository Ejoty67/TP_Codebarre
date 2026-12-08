
#include "generateurcodebarre.h"

#include <QPainter>
#include <QPrinter>
#include <QPrintDialog>
#include <QPaintEvent>
#include <QMessageBox>
#include <QMap>

GenerateurCodeBarre::GenerateurCodeBarre(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(300, 120);
    setMaximumHeight(150);
}

GenerateurCodeBarre::~GenerateurCodeBarre()
{
}

void GenerateurCodeBarre::paintEvent(QPaintEvent *e)
{
    Q_UNUSED(e);

    QPainter painter(this);

    painter.fillRect(rect(), Qt::white);

    if (m_codebarre.isEmpty())
        return;

    QRect zone = rect().adjusted(10, 10, -10, -10);

    dessinerCode39(painter, m_codebarre, zone);
}

void GenerateurCodeBarre::dessiner(const QString &codebarre)
{
    m_codebarre = codebarre;
    update();
}

void GenerateurCodeBarre::dessinerCode39(
    QPainter &painter,
    const QString &codebarre,
    const QRect &zone)
{
    // Encodage Code 39
    static const QMap<QChar, QString> codes = {
        {'0', "nnnwwnwnn"}, {'1', "wnnwnnnnw"},
        {'2', "nnwwnnnnw"}, {'3', "wnwwnnnnn"},
        {'4', "nnnwwnnnw"}, {'5', "wnnwwnnnn"},
        {'6', "nnwwwnnnn"}, {'7', "nnnwnnwnw"},
        {'8', "wnnwnnwnn"}, {'9', "nnwwnnwnn"},
        {'*', "nwnnwnwnn"}
    };

    QString contenu = "*" + codebarre + "*";

    int total = 0;

    for (QChar c : contenu)
    {
        if (!codes.contains(c))
            return;

        const QString pattern = codes.value(c);

        for (QChar p : pattern)
            total += (p == 'w') ? 3 : 1;

        total += 1; // espace entre caractères
    }

    int largeur = zone.width();
    int hauteur = zone.height();

    double unite = largeur / double(total);

    int x = zone.left();

    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);

    for (QChar c : contenu)
    {
        QString pattern = codes.value(c);

        for (int i = 0; i < pattern.size(); ++i)
        {
            int largeurBarre =
                (pattern[i] == 'w')
                    ? qRound(unite * 3)
                    : qRound(unite);

            if (i % 2 == 0)
                painter.drawRect(x, zone.top(),
                                 largeurBarre, hauteur);

            x += largeurBarre;
        }

        x += qRound(unite);
    }
}

void GenerateurCodeBarre::imprimer(const QString &codebarre)
{
    if (codebarre.isEmpty())
        return;

    QPrinter printer;

    QPrintDialog dialog(&printer, this);
    dialog.setWindowTitle(tr("Imprimer"));

    if (dialog.exec() == QDialog::Accepted)
    {
        QPainter painter;

        if (!painter.begin(&printer))
            return;

        QRect zone = printer.pageRect(QPrinter::DevicePixel).toRect();

        painter.fillRect(zone, Qt::white);

        dessinerCode39(painter, codebarre,
                       QRect(zone.left() + 30,
                             zone.top() + 30,
                             zone.width() - 60,
                             150));

        painter.end();
    }
}
