#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QThread>
#include "consoleframework.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class Worker : public QObject {
    Q_OBJECT
public slots:
    void runConsoleProgram();
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void on_inputReturnPressed();
    void on_escButton_clicked();

private:
    Ui::MainWindow *ui;
    CoutRedirector* m_coutBuf;
    CinRedirector* m_cinBuf;
    std::streambuf* m_oldCout;
    std::streambuf* m_oldCin;
    QThread m_workerThread;
};

#endif
