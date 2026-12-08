
#include "mydialog.h"
#include "generateurcodebarre.h"

#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QIntValidator>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>

MyDialog::MyDialog(QWidget *parent)
    : QDialog(parent)
{
    valeur = new QLabel(tr("Code barre :"), this);

    codebarre = new QLineEdit(this);
    intValidator = new QIntValidator(0, 999999999, this);

    codebarre->setValidator(intValidator);

    generateurCodeBarre = new GenerateurCodeBarre(this);

    bGenerer = new QPushButton(tr("Générer"), this);
    bImprimer = new QPushButton(tr("Imprimer"), this);
    bQuitter = new QPushButton(tr("Quitter"), this);

    bImprimer->setEnabled(false);

    connect(bGenerer, SIGNAL(clicked()),
            this, SLOT(generer()));

    connect(bImprimer, SIGNAL(clicked()),
            this, SLOT(imprimer()));

    connect(bQuitter, SIGNAL(clicked()),
            this, SLOT(close()));

    QHBoxLayout *hLayout1 = new QHBoxLayout;
    QHBoxLayout *hLayout2 = new QHBoxLayout;
    QHBoxLayout *hLayout3 = new QHBoxLayout;

    QVBoxLayout *mainLayout = new QVBoxLayout;

    hLayout1->addWidget(valeur);
    hLayout1->addWidget(codebarre);

    hLayout2->addWidget(generateurCodeBarre);

    hLayout3->addWidget(bGenerer);
    hLayout3->addWidget(bImprimer);
    hLayout3->addWidget(bQuitter);

    mainLayout->addLayout(hLayout1);
    mainLayout->addLayout(hLayout2);
    mainLayout->addLayout(hLayout3);

    setLayout(mainLayout);

    setWindowTitle(tr("TP codebarre"));

    setFixedHeight(sizeHint().height());
}

void MyDialog::generer()
{
    QString code = codebarre->text().trimmed();

    if (code.isEmpty())
    {
        QMessageBox::warning(
            this,
            tr("Erreur"),
            tr("Veuillez saisir un code numérique.")
            );

        bImprimer->setEnabled(false);
        return;
    }

    generateurCodeBarre->dessiner(code);

    bImprimer->setEnabled(true);
}

void MyDialog::imprimer()
{
    QString code = codebarre->text().trimmed();

    if (code.isEmpty())
        return;

    generateurCodeBarre->imprimer(code);
}
