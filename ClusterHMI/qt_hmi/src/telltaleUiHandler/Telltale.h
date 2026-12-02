
#ifndef TELLTALE_H
#define TELLTALE_H

#include <QString>

class Telltale
{
public:
    Telltale();
    Telltale(int id,
             const QString& source,
             int position,
             int priority,
             bool bulbcheck,
             int status,
             bool hasDependency);

    // Setters
    void setId(int id);
    void setSource(const QString& source);
    void setPosition(int position);
    void setPriority(int priority);
    void setBulbcheck(bool bulbcheck);
    void setStatus(int status);
    void setHasDependency(bool hasDependency);

    // Getters
    int getId() const;
    QString getSource() const;
    int getPosition() const;
    int getPriority() const;
    bool getBulbcheck() const;
    int getStatus() const;
    bool getHasDependency() const;

private:
    int m_id;
    QString m_source;
    int m_position;
    int m_priority;
    bool m_bulbcheck;
    int m_status;
    bool m_hasDependency;
};

#endif // TELLTALE_H
