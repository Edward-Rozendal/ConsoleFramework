#include "consoleframework.h"
#include <QMetaObject>


std::atomic<bool> g_escapeRequested = false;

bool escapePressed()
{
    if (g_escapeRequested) {
        g_escapeRequested = false;
        return true;
    }
    return false;
}


// ---------------------- std::cout redirect ----------------------

CoutRedirector::CoutRedirector(QTextEdit* outputWidget)
    : m_output(outputWidget)
{
    setp(nullptr, nullptr);
}

CoutRedirector::int_type CoutRedirector::overflow(int_type ch)
{
    if (ch != EOF) {
        QMetaObject::invokeMethod(m_output, [this, ch]() {
            m_output->moveCursor(QTextCursor::End);
            m_output->insertPlainText(QString(QChar(ch)));
        });
    }
    return ch;
}

// ---------------------- std::cin redirect ----------------------

CinRedirector::CinRedirector()
{
    setg(nullptr, nullptr, nullptr);
}

void CinRedirector::pushInput(const QString& text)
{
    QMutexLocker locker(&m_mutex);
    for (QChar c : text)
        m_buffer.push(c.toLatin1());
    m_buffer.push('\n');
    m_wait.wakeOne();
}

CinRedirector::int_type CinRedirector::underflow()
{
    QMutexLocker locker(&m_mutex);

    while (m_buffer.empty())
        m_wait.wait(&m_mutex);

    m_current = m_buffer.front();
    m_buffer.pop();

    setg(&m_current, &m_current, &m_current + 1);
    return traits_type::to_int_type(m_current);
}
