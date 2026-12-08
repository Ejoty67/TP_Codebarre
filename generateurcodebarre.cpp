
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
    int tableSymboles[44] =
        {
            0x034, 0x121, 0x061, 0x160, 0x031, 0x130, 0x070,
            0x025, 0x124, 0x064, 0x109, 0x049, 0x148, 0x019,
            0x118, 0x058, 0x00d, 0x10c, 0x04c, 0x01c, 0x103,
            0x043, 0x142, 0x013, 0x112, 0x052, 0x007, 0x106,
            0x046, 0x016, 0x181, 0x0c1, 0x1c0, 0x091, 0x190,
            0x0d0, 0x085, 0x184, 0x0c4, 0x094, 0x0a8, 0x0a2,
            0x08a, 0x02a
    };

    // Les 44 caractères du Code 39
    QString alphabet = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-. $/+%*";

    // Début et fin du code-barres
    //QString contenu = "*" + codebarre.toUpper() + "*";
    QString contenu = codebarre.toUpper();

    // Vérification des caractères
    for (QChar c : contenu)
    {
        if (!alphabet.contains(c))
            return;
    }

    // Calcul de la largeur totale en unités
    int nbCaracteres = contenu.size();

    int largeurTotale = nbCaracteres * 15 + nbCaracteres - 1;

    // Largeur d'une unité élémentaire
    double unite = double(zone.width()) / largeurTotale;

    double x = zone.left();

    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);

    // Dessin de chaque caractère
    for (QChar c : contenu)
    {
        int index = alphabet.indexOf(c);

        int symbole = tableSymboles[index];

        // Lecture des 9 bits de gauche à droite
        for (int i = 0; i < 9; i++)
        {
            int bit = (symbole >> (8 - i)) & 1;

            // Bit 1 : élément large
            // Bit 0 : élément étroit
            double largeur = bit ? unite * 3 : unite;

            // Bits pairs : barres noires
            // Bits impairs : espaces blancs
            if (i % 2 == 0)
            {
                painter.drawRect(
                    QRectF(x, zone.top(), largeur, zone.height())
                    );
            }

            x += largeur;
        }

        // Espace blanc entre deux caractères
        x += unite;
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
