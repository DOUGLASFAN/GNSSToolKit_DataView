#ifndef NMEA_H
#define NMEA_H

#include "gprmc.h"
#include "gpgga.h"
#include "gpgsa.h"
#include "gpgsv.h"
#include <QVector>

class NMEA
{
public:
    NMEA();

    // Getter functions
    GPRMC getRMC() const;
    GPGGA getGGA() const;
    QVector<GPGSA> getGSAList() const;
    QVector<GPGSV> getGSVList() const;

    // Setter functions
    void setRMC(const GPRMC &rmc);
    void setGGA(const GPGGA &gga);
    void setGSAList(const QVector<GPGSA> &gsaList);
    void setGSVList(const QVector<GPGSV> &gsvList);

    // add functions
    void addGSA(const GPGSA &gsa);
    void addGSV(const GPGSV &gsv);

    // clear functions
    void clearGSAList();
    void clearGSVList();

    // 静态创建方法
    static NMEA fromNMEAStrings(const QVector<QString> &nmeaStrings);

private:
    GPRMC _rmc;
    GPGGA _gga;
    QVector<GPGSA> _gsaList;
    QVector<GPGSV> _gsvList;
};

#endif // NMEA_H
