#ifndef GPGSA_H
#define GPGSA_H

#include <QString>
#include <QVector>

class GPGSA
{
public:
    GPGSA(const QString &mode = "", const QString &fixType = "",
          const QVector<QString> &satellitePrns = QVector<QString>(),
          const QString &pdop = "", const QString &hdop = "",
          const QString &vdop = "");

    // Getter
    QString getMode() const;
    QString getFixType() const;
    QVector<QString> getSatellitePrns() const;
    QString getPdop() const;
    QString getHdop() const;
    QString getVdop() const;

    // Setter
    void setMode(const QString &value);
    void setFixType(const QString &value);
    void setSatellitePrns(const QVector<QString> &value);
    void setPdop(const QString &value);
    void setHdop(const QString &value);
    void setVdop(const QString &value);

    static GPGSA fromString(const QString &nmeaString);

private:
    QString mode;
    QString fixType;
    QVector<QString> satellitePrns;
    QString pdop;
    QString hdop;
    QString vdop;
};

#endif // GPGSA_H
