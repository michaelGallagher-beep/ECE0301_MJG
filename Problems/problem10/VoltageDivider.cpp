#include "VoltageDivider.hpp"

#include <stdexcept>

VoltageDivider::VoltageDivider(double v, double res[], int num_res)
    : Network(num_res + 1, num_res + 1)
{
  if (num_res <= 0)
  {
    throw std::invalid_argument("Voltage divider must have at least one resistor");
  }

  VoltageSource *vs = new VoltageSource(v);
  set_component(0, vs);
  connect_component_terminal_a(0, 0);
  connect_component_terminal_b(0, 1);

  for (int i = 0; i < num_res; i++)
  {
    if (res[i] <= 0)
    {
      throw std::invalid_argument("Resistor value must be positive.");
    }
    
    Resistor *r = new Resistor(res[i]);
    set_component(i + 1, r);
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

  set_node_voltage(0, 0);

  double total_resistance = 0;
  for (int i = 0; i < num_res; i++)
  {
    total_resistance += res[i];
  }

  double lower_resistance = 0;
  for (int i = num_res - 1; i >= 0; i--)
  {
    lower_resistance += res[i];
    set_node_voltage(i + 1, v * lower_resistance / total_resistance);
  }
}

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

void VoltageDivider::set_source_voltage(double v)
{
  set_component_value(0, v);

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
    set_node_voltage(i + 1, v * lower_resistance / total_resistance);
  }
}

void VoltageDivider::set_resistance(int idx, double r)
{
  if (idx<0 || idx >= get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }

  if (r <= 0)
  {
    throw std::invalid_argument("Resistor value must be positive.");
  }

  set_component_value(idx + 1, r);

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
