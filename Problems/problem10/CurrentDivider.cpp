#include "CurrentDivider.hpp"
#include <stdexcept>

CurrentDivider::CurrentDivider(double c, double res[], int num_res): Network(2, num_res+1)
{
  if (num_res < 1)
  {
    throw std::invalid_argument("Current divider must have at least one resistor");
  }

  CurrentSource *cs = new CurrentSource(c);
  set_component(0,cs);
  connect_component_terminal_a(0,0);
  connect_component_terminal_b(0,1);

  for (int i = 0; i < num_res; i++)
  {
    if (res[i] < 0)
    {
      throw std::invalid_argument("Resistance cannot be negative");
    }

    Resistor *r = new Resistor(res[i]);
    set_component(i + 1, r);
    connect_component_terminal_a(i + 1, 0);
    connect_component_terminal_b(i + 1, 1);
  }

  set_node_voltage(0, 0);
  double conductance = 0;
  for (int i = 0; i < num_res; i++)
  {
    if (res[i] == 0)
    {
      set_node_voltage(1, 0);
      conductance = -1;
      break;
    }
    conductance += 1.0 / res[i];
  }
  if (conductance >= 0)
  {
    set_node_voltage(1, c / conductance);
  }
}


int CurrentDivider::get_num_resistors() const
{
  return get_num_components() - 1;
}

double CurrentDivider::get_source_current() const
{
  return get_component_value(0);
}

double CurrentDivider::get_resistance(int idx) const
{
  if (idx < 1 || idx > get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }
  return get_component_value(idx);
}

double CurrentDivider::get_resistor_voltage() const
{
  return get_component_voltage(1);
}

double CurrentDivider::get_resistor_current(int idx) const
{
  if (idx < 1 || idx > get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }

  return get_component_current(idx);
}

void CurrentDivider::set_source_current(double c)
{
  set_component_value(0, c);

  set_node_voltage(0, 0);
  double conductance = 0;
  for (int i = 0; i < get_num_resistors(); i++)
  {
    double resistance = get_resistance(i);
    if (resistance == 0)
    {
      set_node_voltage(1, 0);
      conductance = -1;
      break;
    }
    conductance += 1.0 / resistance;
  }
  if (conductance >= 0)
  {
    set_node_voltage(1, c / conductance);
  }
}

void CurrentDivider::set_resistance(int idx, double r)
{
  if (idx < 1 || idx > get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }

  if (r < 0)
  {
    throw std::invalid_argument("Resistance cannot be negative");
  }

  set_component_value(idx, r);

  set_node_voltage(0, 0);
  double conductance = 0;
  for (int i = 0; i < get_num_resistors(); i++)
  {
    double resistance = get_resistance(i);
    if (resistance == 0)
    {
      set_node_voltage(1, 0);
      return;
    }
    conductance += 1.0 / resistance;
  }

  set_node_voltage(1, get_source_current() / conductance);
}