
#ifndef MYDIALOG_H
#define MYDIALOG_H

#include <QDialog>


class QLineEdit;
class QLabel;
class QPushButton;
class QIntValidator;
class GenerateurCodeBarre;

class MyDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MyDialog(QWidget *parent = nullptr);

private:
    QLineEdit *codebarre;
    QLabel *valeur;

    QPushButton *bGenerer;
    QPushButton *bImprimer;
    QPushButton *bQuitter;

    GenerateurCodeBarre *generateurCodeBarre;

    QIntValidator *intValidator;

private slots:
    void generer();
    void imprimer();
};

#endif
