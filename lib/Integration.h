
#ifndef PCSC_INTEGRATION_H_
#define PCSC_INTEGRATION_H_

#include "Grid.h"
#include "Functions.h"

class Integration {
protected:
    const Grid &grid_;
    const Functions &func_;
public:
    Integration(const Grid &g, const Functions &f);
    virtual ~Integration() = default;
    virtual Point Integrate() const =0;};

class Midpoint : public Integration {
public:
    using Integration::Integration;
    Point Integrate() const override;};

class Trapezoidal : public Integration {
public:
    using Integration::Integration;
    Point Integrate() const override;};

class Simpson : public Integration {
public:
    using Integration::Integration;
    Point Integrate() const override;};

#endif //PCSC_INTEGRATION_H_
