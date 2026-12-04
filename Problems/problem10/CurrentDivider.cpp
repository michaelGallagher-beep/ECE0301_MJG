#include "CurrentDivider.hpp"
#include <stdexcept>

//constructs current divider circuit
CurrentDivider::CurrentDivider(double c, double res[], int num_res): Network(2, num_res+1)
{
  if (num_res < 1)
  {
    throw std::invalid_argument("Current divider must have at least one resistor");
  }

  CurrentSource *cs = new CurrentSource();
  set_component(0,cs);
  connect_component_terminal_a(0,0);
  connect_component_terminal_b(0,1);
  set_component_value(0, c);

  for (int i = 0; i < num_res; i++)
  {
    Resistor *r = new Resistor();
    set_component(i + 1, r);
    set_component_value(i + 1, res[i]);
    //each resistor is connected across the two nodes
    connect_component_terminal_a(i + 1, 0);
    connect_component_terminal_b(i + 1, 1);
  }

  update_node_voltage();
}

//gettor functions for the current divider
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
  if (idx < 0 || idx >= get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }
  return get_component_value(idx + 1);
}

double CurrentDivider::get_resistor_voltage() const
{
  return get_component_voltage(1);
}

double CurrentDivider::get_resistor_current(int idx) const
{
  if (idx < 0 || idx >= get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }

  return get_component_current(idx + 1);
}

//settor functions for the current divider
void CurrentDivider::set_source_current(double c)
{
  set_component_value(0, c);
  update_node_voltage();
}

void CurrentDivider::set_resistance(int idx, double r)
{
  if (idx < 0 || idx >= get_num_resistors())
  {
    throw std::out_of_range("Resistor index out of range");
  }

  set_component_value(idx + 1, r);
  update_node_voltage();
}

//updates the shared node voltage based on the current and resistances
void CurrentDivider::update_node_voltage()
{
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