#ifndef CONSOLEFRAMEWORK_H
#define CONSOLEFRAMEWORK_H

#include <QObject>
#include <QTextEdit>
#include <QMutex>
#include <QWaitCondition>
#include <queue>
#include <atomic>
#include <iostream>
#include <streambuf>


extern std::atomic<bool> g_escapeRequested;

bool escapePressed();
void consoleMain();


// Redirect std::cout to QTextEdit
class CoutRedirector : public std::streambuf {
public:
    CoutRedirector(QTextEdit* outputWidget);

protected:
    virtual int_type overflow(int_type ch) override;

private:
    QTextEdit* m_output;
};


// Redirect std::cin to a queue that blocks until the user provides input.
class CinRedirector : public std::streambuf {
public:
    CinRedirector();

    void pushInput(const QString& text);

protected:
    virtual int_type underflow() override;

private:
    QMutex m_mutex;
    QWaitCondition m_wait;
    std::queue<char> m_buffer;
    char m_current;
};

#endif
