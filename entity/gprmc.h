#ifndef GPRMC_H
#define GPRMC_H

#include <QString>
#include <QDateTime>

class GPRMC
{
public:
    GPRMC(const QString &utcTime = "", const QString &status = "",
          const QString &latitude = "", const QString &latDirection = "",
          const QString &longitude = "", const QString &lonDirection = "",
          const QString &speed = "", const QString &course = "",
          const QString &date = "", const QString &magneticVariation = "",
          const QString &magVarDirection = "", const QString &mode = "");

    // Getter
    QString getUtcTime() const;
    QString getStatus() const;
    QString getLatitude() const;
    QString getLatDirection() const;
    QString getLongitude() const;
    QString getLonDirection() const;
    QString getSpeed() const;
    QString getCourse() const;
    QString getDate() const;
    QString getMagneticVariation() const;
    QString getMagVarDirection() const;
    QString getMode() const;

    // Setter
    void setUtcTime(const QString &value);
    void setStatus(const QString &value);
    void setLatitude(const QString &value);
    void setLatDirection(const QString &value);
    void setLongitude(const QString &value);
    void setLonDirection(const QString &value);
    void setSpeed(const QString &value);
    void setCourse(const QString &value);
    void setDate(const QString &value);
    void setMagneticVariation(const QString &value);
    void setMagVarDirection(const QString &value);
    void setMode(const QString &value);

    static GPRMC fromString(const QString &nmeaString);

    QDateTime getDateTime() const;

private:
    QString utcTime;
    QString status;
    QString latitude;
    QString latDirection;
    QString longitude;
    QString lonDirection;
    QString speed;
    QString course;
    QString date;
    QString magneticVariation;
    QString magVarDirection;
    QString mode;
};

#endif // GPRMC_H
