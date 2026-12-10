#ifndef VOLTAGE_DIVIDER_HPP
#define VOLTAGE_DIVIDER_HPP
#include <stdexcept>

#include "Network.hpp"
#include "VoltageSource.hpp"
#include "Resistor.hpp"

class VoltageDivider : public Network
{
private:
  void update_node_voltages();

public:
  VoltageDivider(double v, double res[], int num_res);
  int get_num_resistors() const;
  virtual double get_source_voltage() const;
  double get_resistance(int idx) const;
  double get_resistor_voltage(int idx) const;
  double get_loop_current() const;

  void set_source_voltage(double v);
  void set_resistance(int idx, double r);
};

class Potentiometer : public VoltageDivider
{
  public:
  Potentiometer(double vs, double rt, double k) : VoltageDivider(vs, new double[2]{rt * (1 - k),rt * k}, 2)
  {
  }

  void set_wiper(double k)
  {
    if (k < 0 || k > 1)
    {
      throw std::invalid_argument("Wiper position must be between 0 and 1");
    }
    double rt = get_resistance(0) + get_resistance(1);
    set_resistance(0, rt * (1 - k));
    set_resistance(1, rt * k);
  }

  double get_output_voltage() const
  {
    return get_resistor_voltage(1);
  }
};
#endif