#ifndef NMEA_H
#define NMEA_H

class NMEA
{
public:
    NMEA();

    // Get方法
    GPRMC getRMC();
    GPGGA getGga() const;
    QVector<GPGSA> getGsaList() const;
    QVector<GPGSV> getGsvList() const;

    // Setter方法
    void setRmc(const GPRMC &rmc);
    void setGga(const GPGGA &gga);
    void setGsaList(const QVector<GPGSA> &gsaList);
    void setGsvList(const QVector<GPGSV> &gsvList);

    // 添加方法
    void addGsa(const GPGSA &gsa);
    void addGsv(const GPGSV &gsv);

    // 清空方法
    void clearGsaList();
    void clearGsvList();

    // 静态创建方法
    static NMEA fromNmeaStrings(const QVector<QString> &nmeaStrings);

private:
    GPRMC rmc;
    GPGGA gga;
    QVector<GPGSA> gsaList;
    QVector<GPGSV> gsvList;
};

#endif // NMEA_H
