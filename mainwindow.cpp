#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QStyleFactory>
#include <QIntValidator>
#include <QDebug>
#include <QTimer>
#include <QLineEdit>
#include <QDial>
#include <QLCDNumber>
#include <QFileDialog>
#include <QJsonDocument>
#include <QMessageBox>
#include <QFile>
#include <QDataStream>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QApplication::setStyle(QStyleFactory::create("fusion"));

    //Desactivo Diales
    ui->QinT1->setEnabled(false);
    ui->QoutT1->setEnabled(false);
    ui->QoutT2->setEnabled(false);
    ui->QoutT3->setEnabled(false);

    connect(ui->Comienzo, SIGNAL(toggled(bool)), this, SLOT(check_star(bool)));
    connect(&timer, SIGNAL(timeout()), this, SLOT(updateSimulation()));

    connect(ui->FlowInT1,  SIGNAL(editingFinished()), this, SLOT(QDial_FlowInT1()));
    connect(ui->FlowOutT1, SIGNAL(editingFinished()), this, SLOT(QDial_FlowOutT1()));
    connect(ui->FlowOutT2, SIGNAL(editingFinished()), this, SLOT(QDial_FlowOutT2()));
    connect(ui->FlowOutT3, SIGNAL(editingFinished()), this, SLOT(QDial_FlowOutT3()));

    connect(ui->QinT1,  SIGNAL(valueChanged(int)), this, SLOT(QLCD_T1(int)));
    connect(ui->QoutT1, SIGNAL(valueChanged(int)), this, SLOT(QLCD_outT1(int)));
    connect(ui->QoutT2, SIGNAL(valueChanged(int)), this, SLOT(QLCD_T2(int)));
    connect(ui->QoutT3, SIGNAL(valueChanged(int)), this, SLOT(QLCD_T3(int)));

    connect(ui->CapNum1, SIGNAL(editingFinished()), this, SLOT(onCapNum1Edited()));
    connect(ui->CapNum2, SIGNAL(editingFinished()), this, SLOT(onCapNum2Edited()));
    connect(ui->CapNum3, SIGNAL(editingFinished()), this, SLOT(onCapNum3Edited()));

    connect(ui->actionAbrir,SIGNAL(triggered()),this,SLOT(onActionAbrir()));
    connect(ui->actionGuardar,SIGNAL(triggered()),this,SLOT(onActionGuardar()));
    connect(ui->actionGuardar_como, SIGNAL(triggered()),this,SLOT(onActionGuardarComo()));

    timer.setInterval(1000);
    Ability_Caudal();
    QDial_FlowInT1();
    QDial_FlowOutT1();
    QDial_FlowOutT2();
    QDial_FlowOutT3();

    check_star(ui->Comienzo->isChecked());
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::check_star(bool checked)
{
    if (checked) {
        // Habilito diales
        ui->QinT1->setEnabled(true);
        ui->QoutT1->setEnabled(true);
        ui->QoutT2->setEnabled(true);
        ui->QoutT3->setEnabled(true);

        // Bloqueo capacidades y entradas de Qmax
        ui->CapNum1->setReadOnly(true);
        ui->CapNum2->setReadOnly(true);
        ui->CapNum3->setReadOnly(true);

        ui->FlowInT1->setReadOnly(true);
        ui->FlowOutT1->setReadOnly(true);
        ui->FlowOutT2->setReadOnly(true);
        ui->FlowOutT3->setReadOnly(true);

        // Re-sincronizo diales contra Qmax por las dudas
        QDial_FlowInT1();
        QDial_FlowOutT1();
        QDial_FlowOutT2();
        QDial_FlowOutT3();

        timer.start();

    } else {
        // Apago diales
        ui->QinT1->setEnabled(false);
        ui->QoutT1->setEnabled(false);
        ui->QoutT2->setEnabled(false);
        ui->QoutT3->setEnabled(false);

        // Vuelvo a permitir editar capacidades y Qmax
        ui->CapNum1->setReadOnly(false);
        ui->CapNum2->setReadOnly(false);
        ui->CapNum3->setReadOnly(false);

        ui->FlowInT1->setReadOnly(false);
        ui->FlowOutT1->setReadOnly(false);
        ui->FlowOutT2->setReadOnly(false);
        ui->FlowOutT3->setReadOnly(false);

        timer.stop();
    }
}

void MainWindow::updateSimulation()
{
    if(!ui->Comienzo->isChecked())return;
    updateThreeTanks(ui->QinT1,ui->QoutT1,ui->Tanque1,ui->QoutT2,ui->Tanque2,ui->EneableT2,ui->QoutT3,ui->Tanque3,ui->EneableT3);
}

void MainWindow::Ability_Caudal()
{
    auto *val = new QIntValidator(0, 1000000, this);

    // Capacidades (L)
    ui->CapNum1->setValidator(val);
    ui->CapNum1->setPlaceholderText("Litros (ej. 1000)");
    ui->CapNum2->setValidator(val);
    ui->CapNum2->setPlaceholderText("Litros (ej. 1000)");
    ui->CapNum3->setValidator(val);
    ui->CapNum3->setPlaceholderText("Litros (ej. 1000)");

    // Qmax (L/h)
    ui->FlowInT1->setValidator(val);
    ui->FlowInT1->setPlaceholderText("L/h (ej. 500)");
    ui->FlowOutT1->setValidator(val);
    ui->FlowOutT1->setPlaceholderText("L/h (ej. 500)");
    ui->FlowOutT2->setValidator(val);
    ui->FlowOutT2->setPlaceholderText("L/h (ej. 500)");
    ui->FlowOutT3->setValidator(val);
    ui->FlowOutT3->setPlaceholderText("L/h (ej. 500)");
}
void MainWindow::Qin_Qout(QLineEdit* src, QDial* dial)
{
    bool ok = false;
    int maxInt = src->text().toInt(&ok);
    if (!ok || maxInt < 0) maxInt = 0;

    dial->setRange(0, maxInt);

    if (dial->value() > maxInt) dial->setValue(maxInt);
}
void MainWindow::QDial_FlowInT1() { Qin_Qout(ui->FlowInT1,  ui->QinT1);  }
void MainWindow::QDial_FlowOutT1(){ Qin_Qout(ui->FlowOutT1, ui->QoutT1); }
void MainWindow::QDial_FlowOutT2(){ Qin_Qout(ui->FlowOutT2, ui->QoutT2); }
void MainWindow::QDial_FlowOutT3(){ Qin_Qout(ui->FlowOutT3, ui->QoutT3); }
void MainWindow::QLCD_T1(int value)
{
    Qin_T1 = value;
    ui->ContadorQin->display(value);
}

void MainWindow::QLCD_outT1(int value)
{
    Qout_T1 = value;
    ui->ContadorQout->display(value);
}
void MainWindow::QLCD_T2(int value)
{
    Qout_T2 = value;
    ui->ConQoutT2->display(value);
}

void MainWindow::QLCD_T3(int value)
{
    Qout_T3 = value;
    ui->ConOutT3->display(value);
}

void MainWindow::updateThreeTanks(
    QDial* dial_in_T1,   QDial* dial_out_T1, QProgressBar* Tanque1,
    QDial* dial_out_T2,  QProgressBar* Tanque2, QCheckBox* enable_T2,
    QDial* dial_out_T3,  QProgressBar* Tanque3, QCheckBox* enable_T3
    )
{
    if (!dial_in_T1 || !dial_out_T1 || !Tanque1 || !dial_out_T2 || !Tanque2 || !dial_out_T3 || !Tanque3)
        return;

    double dt_h = (timer.interval() / 3600000.0);
    if (dt_h <= 0.0) return;

    double L1 = Tanque1->value();
    double C1 = Tanque1->maximum();
    double L2 = Tanque2->value();
    double C2 = Tanque2->maximum();
    double L3 = Tanque3->value();
    double C3 = Tanque3->maximum();

    if (C1 <= 0.0 || C2 <= 0.0 || C3 <= 0.0) return;

    double Rest_T1 = 0.10 * C1;
    double Rest_T2 = 0.10 * C2;
    double Rest_T3 = 0.10 * C3;

    // Caudales pedidos
    double qin1_req  = dial_in_T1->value();
    double qout1_req = dial_out_T1->value();
    double qout2_req = dial_out_T2->value();
    double qout3_req = dial_out_T3->value();

    // Ingreso T1
    double qin1_eff = qin1_req;
    if (L1 >= C1) {
        qin1_eff = 0.0;
        L1 = C1;
        if (dial_in_T1->value() != 0) dial_in_T1->setValue(0);
    } else {
        double espacio1_L  = C1 - L1;
        double qmax_in1    = espacio1_L / dt_h;
        if (qin1_eff > qmax_in1) qin1_eff = qmax_in1;
        if (qin1_eff < 0.0)      qin1_eff = 0.0;
    }

    // Distribución de salida de T1
    bool on2 = (enable_T2 && enable_T2->isChecked());
    bool on3 = (enable_T3 && enable_T3->isChecked());

    double f2 = 0.0;
    double f3 = 0.0;

    if (on2 && on3) {
        f2 = 0.5;
        f3 = 0.5;
    } else if (on2) {
        f2 = 1.0;
        f3 = 0.0;
    } else if (on3) {
        f2 = 0.0;
        f3 = 1.0;
    } else {
        f2 = 0.0;
        f3 = 0.0;
    }

    if (f2 == 0.0 && f3 == 0.0) {
        if (dial_out_T1->value() != 0)
            dial_out_T1->setValue(0);
        qout1_req = 0.0;
    }

    // Limites del caudal de salida de T1
    double max_out_by_level = 0.0;
    if (L1 > 0.0)
        max_out_by_level = L1 / dt_h;

    double margen1_L = L1 - Rest_T1;
    if (margen1_L < 0.0)
        margen1_L = 0.0;
    double max_out_by_10pct = margen1_L / dt_h;

    double cap2_q = 0.0;
    if (f2 > 0.0) {
        double espacio2_L = C2 - L2;
        if (espacio2_L > 0.0)
            cap2_q = espacio2_L / dt_h;
        else
            cap2_q = 0.0;
    }

    double cap3_q = 0.0;
    if (f3 > 0.0) {
        double espacio3_L = C3 - L3;
        if (espacio3_L > 0.0)
            cap3_q = espacio3_L / dt_h;
        else
            cap3_q = 0.0;
    }

    double max_out_by_down = 1e300;
    if (f2 > 0.0) {
        double val = cap2_q / f2;
        if (val < max_out_by_down)
            max_out_by_down = val;
    }
    if (f3 > 0.0) {
        double val = cap3_q / f3;
        if (val < max_out_by_down)
            max_out_by_down = val;
    }
    if (f2 == 0.0 && f3 == 0.0)
        max_out_by_down = 0.0;

    double qout1_eff = qout1_req;
    if (qout1_eff > max_out_by_level)
        qout1_eff = max_out_by_level;

    if (qout1_eff > max_out_by_10pct)
        qout1_eff = max_out_by_10pct;

    if (qout1_eff > max_out_by_down)
        qout1_eff = max_out_by_down;

    if (qout1_eff < 0.0)
        qout1_eff = 0.0;

    if (qout1_eff == 0.0 && dial_out_T1->value() != 0)
        dial_out_T1->setValue(0);

    double qin2_from_T1 = f2 * qout1_eff;
    double qin3_from_T1 = f3 * qout1_eff;

    // Egresos de T2 y T3
    double qout2_eff = qout2_req;
    if (L2 <= Rest_T2) {
        qout2_eff = 0.0;
        if (dial_out_T2->value() != 0)
            dial_out_T2->setValue(0);
    } else {
        double margen2_L = L2 - Rest_T2;
        double max10_2 = margen2_L / dt_h;
        double maxlvl_2 = L2 / dt_h;
        double lim2;
        if (max10_2 < maxlvl_2)
            lim2 = max10_2;
        else
            lim2 = maxlvl_2;

        if (qout2_eff > lim2)
            qout2_eff = lim2;
        if (qout2_eff < 0.0)
            qout2_eff = 0.0;
    }

    double qout3_eff = qout3_req;
    if (L3 <= Rest_T3) {
        qout3_eff = 0.0;
        if (dial_out_T3->value() != 0)
            dial_out_T3->setValue(0);
    } else {
        double margen3_L = L3 - Rest_T3;
        double max10_3 = margen3_L / dt_h;
        double maxlvl_3 = L3 / dt_h;
        double lim3;
        if (max10_3 < maxlvl_3)
            lim3 = max10_3;
        else
            lim3 = maxlvl_3;

        if (qout3_eff > lim3)
            qout3_eff = lim3;
        if (qout3_eff < 0.0)
            qout3_eff = 0.0;
    }

    double L1_new = L1 + (qin1_eff - qout1_eff) * dt_h;
    if (L1_new < 0.0) L1_new = 0.0;
    if (L1_new > C1)  L1_new = C1;

    double L2_new = L2 + (qin2_from_T1 - qout2_eff) * dt_h;
    if (L2_new < 0.0) L2_new = 0.0;
    if (L2_new > C2)  L2_new = C2;

    double L3_new = L3 + (qin3_from_T1 - qout3_eff) * dt_h;
    if (L3_new < 0.0) L3_new = 0.0;
    if (L3_new > C3)  L3_new = C3;

    // Actualizar interfaz
    Tanque1->setValue((int)L1_new);
    Tanque2->setValue((int)L2_new);
    Tanque3->setValue((int)L3_new);
}
void MainWindow::onCapNum1Edited()
{
    bool ok = false;
    int cap = ui->CapNum1->text().toInt(&ok);
    if (ok && cap > 0) ui->Tanque1->setMaximum(cap);
}

void MainWindow::onCapNum2Edited()
{
    bool ok = false;
    int cap = ui->CapNum2->text().toInt(&ok);
    if (ok && cap > 0) ui->Tanque2->setMaximum(cap);
}

void MainWindow::onCapNum3Edited()
{
    bool ok = false;
    int cap = ui->CapNum3->text().toInt(&ok);
    if (ok && cap > 0) ui->Tanque3->setMaximum(cap);
}

void MainWindow::onActionGuardar()
{
    if (m_currentFilePath.isEmpty()) {
        onActionGuardarComo();
        return;
    }
    if (!guardarBinario(m_currentFilePath)) {
        QMessageBox::warning(this, "Guardar", "No se pudo guardar el archivo.");
    }
}

void MainWindow::onActionGuardarComo()
{
    QString path = QFileDialog::getSaveFileName(
        this, "Guardar simulación",
        m_currentFilePath.isEmpty() ? "simulacion.tank" : m_currentFilePath,
        "Simulación (*.tank);;Todos los archivos (*.*)"
        );
    if (path.isEmpty()) return;

    m_currentFilePath = path;
    onActionGuardar();
}

void MainWindow::onActionAbrir()
{
    QString path = QFileDialog::getOpenFileName(
        this, "Abrir simulación",
        QString(),
        "Simulación (*.tank);;Todos los archivos (*.*)"
        );
    if (path.isEmpty()) return;

    if (!abrirBinario(path)) {
        QMessageBox::warning(this, "Abrir", "No se pudo abrir o leer el archivo.");
        return;
    }
    m_currentFilePath = path;
}
bool MainWindow::guardarBinario(const QString &ruta)
{
    QFile f(ruta);
    if (!f.open(QIODevice::WriteOnly)) return false;

    QDataStream out(&f);
    out.setVersion(QDataStream::Qt_6_5);

    // Capacidades
    out << ui->CapNum1->text();
    out << ui->CapNum2->text();
    out << ui->CapNum3->text();

    // Niveles
    out << ui->Tanque1->value();
    out << ui->Tanque2->value();
    out << ui->Tanque3->value();

    // Checks
    out << ui->EneableT2->isChecked();
    out << ui->EneableT3->isChecked();
    out << ui->Comienzo->isChecked();

    // Qmax
    out << ui->FlowInT1->text();
    out << ui->FlowOutT1->text();
    out << ui->FlowOutT2->text();
    out << ui->FlowOutT3->text();

    // Diales
    out << ui->QinT1->value();
    out << ui->QoutT1->value();
    out << ui->QoutT2->value();
    out << ui->QoutT3->value();

    f.close();
    return true;
}

bool MainWindow::abrirBinario(const QString &ruta)
{
    QFile f(ruta);
    if (!f.open(QIODevice::ReadOnly)) return false;

    QDataStream in(&f);
    in.setVersion(QDataStream::Qt_6_5);

    QString cap1, cap2, cap3;
    int L1, L2, L3;
    bool en2, en3, run;
    QString qin1_max, qout1_max, qout2_max, qout3_max;
    int qin1, qout1, qout2, qout3;

    in >> cap1 >> cap2 >> cap3;
    in >> L1 >> L2 >> L3;
    in >> en2 >> en3 >> run;
    in >> qin1_max >> qout1_max >> qout2_max >> qout3_max;
    in >> qin1 >> qout1 >> qout2 >> qout3;

    if (in.status() != QDataStream::Ok) {
        f.close();
        return false;
    }
    f.close();

    ui->CapNum1->setText(cap1);
    ui->CapNum2->setText(cap2);
    ui->CapNum3->setText(cap3);

    ui->FlowInT1->setText(qin1_max);
    ui->FlowOutT1->setText(qout1_max);
    ui->FlowOutT2->setText(qout2_max);
    ui->FlowOutT3->setText(qout3_max);

    QDial_FlowInT1();
    QDial_FlowOutT1();
    QDial_FlowOutT2();
    QDial_FlowOutT3();
    onCapNum1Edited();
    onCapNum2Edited();
    onCapNum3Edited();

    ui->Tanque1->setValue(L1);
    ui->Tanque2->setValue(L2);
    ui->Tanque3->setValue(L3);

    ui->EneableT2->setChecked(en2);
    ui->EneableT3->setChecked(en3);
    ui->Comienzo->setChecked(run);

    ui->QinT1->setValue(qin1);
    ui->QoutT1->setValue(qout1);
    ui->QoutT2->setValue(qout2);
    ui->QoutT3->setValue(qout3);

    return true;
}
