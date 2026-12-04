#include "Resistor.hpp"
#include<stdexcept>

void Resistor::set_value(double r)
{
  if (r < 0)
  {
    throw std::invalid_argument("Resistor value must be positive.");
  }
  Component::set_value(r);
}

//calculates current through resistor
double Resistor::get_current() const
{
  if (get_value() ==0)
  {
    throw std::logic_error("Resistor value must be positive.");
  }
  
  double voltage=get_voltage();
  double resistance=get_value();
  return voltage/resistance;
}