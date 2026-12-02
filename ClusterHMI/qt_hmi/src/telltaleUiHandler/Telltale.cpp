
#include "Telltale.h"

// Default constructor
Telltale::Telltale()
    : m_id(0),
    m_source(""),
    m_position(0),
    m_priority(0),
    m_bulbcheck(false),
    m_status(0),
    m_hasDependency(false)
{
}

// Parameterized constructor
Telltale::Telltale(int id,
                   const QString& source,
                   int position,
                   int priority,
                   bool bulbcheck,
                   int status,
                   bool hasDependency)
    : m_id(id),
    m_source(source),
    m_position(position),
    m_priority(priority),
    m_bulbcheck(bulbcheck),
    m_status(status),
    m_hasDependency(hasDependency)
{
}

// Setters
void Telltale::setId(int id)
{
    m_id = id;
}

void Telltale::setSource(const QString& source)
{
    m_source = source;
}

void Telltale::setPosition(int position)
{
    m_position = position;
}

void Telltale::setPriority(int priority)
{
    m_priority = priority;
}

void Telltale::setBulbcheck(bool bulbcheck)
{
    m_bulbcheck = bulbcheck;
}

void Telltale::setStatus(int status)
{
    m_status = status;
}

void Telltale::setHasDependency(bool hasDependency)
{
    m_hasDependency = hasDependency;
}

// Getters
int Telltale::getId() const
{
    return m_id;
}

QString Telltale::getSource() const
{
    return m_source;
}

int Telltale::getPosition() const
{
    return m_position;
}

int Telltale::getPriority() const
{
    return m_priority;
}

bool Telltale::getBulbcheck() const
{
    return m_bulbcheck;
}

int Telltale::getStatus() const
{
    return m_status;
}

bool Telltale::getHasDependency() const
{
    return m_hasDependency;
}
