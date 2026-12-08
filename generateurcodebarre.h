
#ifndef GENERATEURCODEBARRE_H
#define GENERATEURCODEBARRE_H

#include <QWidget>
#include <QString>
#include <QPainter>
#include <QString>
#include <QPaintEvent>

class GenerateurCodeBarre : public QWidget
{
    Q_OBJECT

public:
    explicit GenerateurCodeBarre(QWidget *parent = nullptr);
    ~GenerateurCodeBarre();

    void imprimer(const QString &codebarre);
    void dessiner(const QString &codebarre);

protected:
    void paintEvent(QPaintEvent *e) override;

private:
    QString m_codebarre;

    void dessinerCode39(QPainter &painter,
                        const QString &codebarre,
                        const QRect &zone);
};

#endif // GENERATEURCODEBARRE_H
