#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QTimer>
#include <QMainWindow>
#include <QLineEdit>
#include <QDial>
#include<QCheckBox>
#include<QProgressBar>
#include <QString>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void check_star(bool checked);
    void updateSimulation();
    void QDial_FlowInT1();
    void QDial_FlowOutT1();
    void QDial_FlowOutT2();
    void QDial_FlowOutT3();
    void QLCD_T1(int value);
    void QLCD_outT1(int value);
    void QLCD_T2(int value);
    void QLCD_T3(int value);
    void onCapNum1Edited();
    void onCapNum2Edited();
    void onCapNum3Edited();
    void onActionGuardar();
    void onActionGuardarComo();
    void onActionAbrir();

private:
    void Qin_Qout(QLineEdit* src, QDial* dial);
    void Ability_Caudal();
    void updateThreeTanks(
        QDial* dial_in_T1,   QDial* dial_out_T1, QProgressBar* Tanque1,
        QDial* dial_out_T2,  QProgressBar* Tanque2, QCheckBox* enable_T2,
        QDial* dial_out_T3,  QProgressBar* Tanque3, QCheckBox* enable_T3);
    int Qin_T1=0;
    int Qout_T1=0;
    int Qout_T2=0;
    int Qout_T3=0;
    Ui::MainWindow *ui;
    QTimer timer;
    bool guardarBinario(const QString &ruta);
    bool abrirBinario(const QString &ruta);
    QString m_currentFilePath;

};
#endif // MAINWINDOW_H
