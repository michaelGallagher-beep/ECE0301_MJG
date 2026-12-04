#include "PracticalVsCircuit.hpp"
#include <cmath>
#include <stdexcept>

//constructs a practical source using its internal resistance and load
PracticalVsCircuit::PracticalVsCircuit(double vs, double rs, double rl)
    : VoltageDivider(vs,
    [] (double source_r, double load_r)
   {
    if (source_r <= 0)
    {
      throw std::invalid_argument("Source resistance must be positive");
    }
    if (load_r <= 0)
    {
      throw std::invalid_argument("Load resistance must be positive");
    }

    static double resistances[2];
    resistances[0] = source_r;
    resistances[1] = load_r;
     return resistances;
  }(rs, rl),
  2)
{
}

double PracticalVsCircuit::get_source_voltage() const
{
  //calculates the voltage across the load
  double source_resistance = VoltageDivider::get_resistance(0);
  double load_resistance = VoltageDivider::get_resistance(1);
  return VoltageDivider::get_source_voltage() * load_resistance /
         (source_resistance + load_resistance);
}

void PracticalVsCircuit::set_load(double rl)
{
  if (rl <= 0)
  {
    throw std::invalid_argument("Load resistance must be positive");
  }

  VoltageDivider::set_resistance(1, rl);
}

double PracticalVsCircuit::get_load_power() const
{
  //calculates power from the load voltage and resistance
  double load_voltage = get_source_voltage();
  return load_voltage * load_voltage / VoltageDivider::get_resistance(1);
}

bool PracticalVsCircuit::maximum_power_transfer(double rl)
{
  if (rl <= 0)
  {
    throw std::invalid_argument("Load resistance must be positive");
  }

  //maximum power is transferred when load and source resistances match
  double source_resistance = VoltageDivider::get_resistance(0);
  double tolerance = 1e-9;
  return std::abs(rl - source_resistance) <= tolerance;
}