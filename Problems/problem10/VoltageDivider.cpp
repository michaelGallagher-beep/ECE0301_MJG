#include "VoltageDivider.hpp"

#include <stdexcept>

//constructs a series voltage divider
VoltageDivider::VoltageDivider(double v, double res[], int num_res)
    : Network(num_res + 1, num_res + 1)
{
  if (num_res <= 0)
  {
    throw std::invalid_argument("Voltage divider must have at least one resistor");
  }

  VoltageSource *vs = new VoltageSource();
  set_component(0, vs);
  connect_component_terminal_a(0, 0);
  connect_component_terminal_b(0, 1);
  set_component_value(0, v);

  for (int i = 0; i < num_res; i++)
  {
    Resistor *r = new Resistor();
    set_component(i + 1, r);
    set_component_value(i + 1, res[i]);
    connect_component_terminal_b(i + 1, i + 1);
    
    if (i == num_res - 1)
    {
      connect_component_terminal_a(i + 1, 0);
    }
    else
    {
      connect_component_terminal_a(i + 1, i + 2);
    }
  }

  update_node_voltages();
}

//gettor functions for the voltage divider
int VoltageDivider:: get_num_resistors() const
{
  return get_num_components() - 1;
}

double VoltageDivider::get_source_voltage() const
{
  return get_component_value(0);
}

double VoltageDivider::get_resistance(int idx) const
{
  if (idx < 0 || idx >= get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }
  return get_component_value(idx + 1);
}

double VoltageDivider::get_resistor_voltage(int idx) const
{
  if (idx <0 || idx >= get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }
  return get_component_voltage(idx + 1);
}

double VoltageDivider::get_loop_current() const
{
  double total_resistance = 0.0;
  for (int i = 0; i < get_num_resistors(); i++)
  {
    total_resistance += get_resistance(i);
  }
  return get_source_voltage() / total_resistance;
}

//settor functions for the voltage divider
void VoltageDivider::set_source_voltage(double v)
{
  set_component_value(0, v);
  update_node_voltages();
}

void VoltageDivider::set_resistance(int idx, double r)
{
  if (idx<0 || idx >= get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }

  set_component_value(idx + 1, r);
  update_node_voltages();
}

//updates the node voltages based on the source voltage and resistances
void VoltageDivider::update_node_voltages()
{
  set_node_voltage(0, 0);

  double total_resistance = 0;
  for (int i = 0; i < get_num_resistors(); i++)
  {
    total_resistance += get_resistance(i);
  }

  double lower_resistance = 0;
  for (int i = get_num_resistors() - 1; i >= 0; i--)
  {
    lower_resistance += get_resistance(i);
    set_node_voltage(i + 1, VoltageDivider::get_source_voltage() *
                                 lower_resistance / total_resistance);
  }
}
