#include "Fox.hpp"
 
const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;
 
Fox::Fox() : energy(7 * MOVE_ENERGY), move_index(0)
{
}
 
Fox::Fox(int e) : energy(e), move_index(0)
{
}
 
AgentType Fox::get_type() const
{
  return FOX;
}
 
int Fox::get_energy() const
{
  return energy;
}
 
void Fox::energize(int e)
{
  energy += e;
}
 
Direction Fox::action() const
{
  if (move_index == MOVES - 1)
  {
    return LEFT;
  }
  return UP;
}
 
Direction Fox::next_action()
{
  move_index = (move_index + 1) % MOVES;
  return action();
}
 
bool Fox::can_act() const
{
  return energy > 0;
}
 
bool Fox::act()
{
  if (!can_act())
  {
    return false;
  }
  energy -= MOVE_ENERGY;
  if (energy < 0)
  {
    energy = 0;
  }
  next_action();
  return true;
}