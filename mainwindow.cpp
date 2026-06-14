#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QKeyEvent>

#include <iostream>

// -----------------------------------------------------------------

void Worker::runConsoleProgram()
{
    consoleMain();
    std::cout << "\n==== Console program ended. ====\n";
}

// ---------------------- MainWindow ----------------------

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Redirect cout
    m_coutBuf = new CoutRedirector(ui->textEdit);
    m_oldCout = std::cout.rdbuf(m_coutBuf);

    // Redirect cin
    m_cinBuf = new CinRedirector();
    m_oldCin = std::cin.rdbuf(m_cinBuf);
    connect(ui->inputLine, &QLineEdit::returnPressed, this, &MainWindow::on_inputReturnPressed);

    // Worker thread
    Worker* worker = new Worker();
    worker->moveToThread(&m_workerThread);
    connect(&m_workerThread, &QThread::started, worker, &Worker::runConsoleProgram);
    m_workerThread.start();

    ui->inputLine->setFocus();
}

MainWindow::~MainWindow()
{
    std::cout.rdbuf(m_oldCout);
    std::cin.rdbuf(m_oldCin);
    m_workerThread.quit();
    m_workerThread.wait();
    delete ui;
}

void MainWindow::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        on_escButton_clicked();
        return;
    }

    QMainWindow::keyPressEvent(event);
}

void MainWindow::on_inputReturnPressed()
{
    QString text = ui->inputLine->text();
    ui->inputLine->clear();

    // Echo input to the text edit.
    ui->textEdit->moveCursor(QTextCursor::End);
    ui->textEdit->insertPlainText(text + "\n");

    m_cinBuf->pushInput(text);
}

void MainWindow::on_escButton_clicked()
{
    ui->inputLine->setFocus();
    g_escapeRequested = true;
}
