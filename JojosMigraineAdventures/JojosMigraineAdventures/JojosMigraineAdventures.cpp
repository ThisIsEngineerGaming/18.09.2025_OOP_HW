#include <iostream>
using namespace std;

class Ability
{
public:
    virtual const char* GetName() = 0;
    virtual bool IsFly() { return false; }
    virtual ~Ability() {}
};

class Fly : public Ability
{
public:
    virtual void FlyAction() = 0;
    bool IsFly() override { return true; }
};

class SuperStrength : public Ability
{
public:
    virtual void StrengthAction() = 0;
};

class LightsaberSkill : public Ability
{
public:
    virtual void SaberAction() = 0;
};

class ForceFly : public Fly
{
public:
    const char* GetName()
    {
        return "Force Flight";
    }
    void FlyAction()
    {
        cout << "Flying with the Force!\n";
    }
};

class ForceStrength : public SuperStrength
{
public:
    const char* GetName()
    {
        return "Force Super Strength";
    }
    void StrengthAction()
    {
        cout << "Lifting huge objects with the Force!\n";
    }
};

class BlueCrystal : public LightsaberSkill
{
public:
    const char* GetName()
    {
        return "Blue Lightsaber Crystal";
    }
    void SaberAction()
    {
        cout << "Fighting with a blue lightsaber!\n";
    }
};

class RedCrystal : public LightsaberSkill
{
public:
    const char* GetName()
    {
        return "Red Lightsaber Crystal";
    }
    void SaberAction()
    {
        cout << "Fighting with a red lightsaber!\n";
    }
};

class Side
{
public:
    virtual const char* GetSide() = 0;
    virtual ~Side() {}
};

class Good : public Side
{
public:
    const char* GetSide()
    {
        return "Good";
    }
};

class Evil : public Side
{
public:
    const char* GetSide()
    {
        return "Evil";
    }
};

class Race
{
public:
    virtual const char* GetRace() = 0;
    virtual ~Race() {}
};

class Human : public Race
{
public:
    const char* GetRace()
    {
        return "Human";
    }
};

class Alien : public Race
{
public:
    const char* GetRace()
    {
        return "Alien";
    }
};

class Godlike : public Race
{
public:
    const char* GetRace()
    {
        return "Godlike";
    }
};

class SuperHero
{
protected:
    const char* name;
    Side* side;
    Race* race;
    Ability* abilities[10];
    int abilityCount;

public:
    SuperHero(const char* n, Side* s, Race* r)
    {
        name = n;
        side = s;
        race = r;
        abilityCount = 0;
    }

    void AddAbility(Ability* a)
    {
        if (abilityCount < 10) abilities[abilityCount++] = a;
    }

    const char* GetName()
    {
        return name;
    }

    const char* GetSide()
    {
        return side->GetSide();
    }

    const char* GetRace()
    {
        return race->GetRace();
    }

    bool CanFly()
    {
        for (int i = 0; i < abilityCount; i++)
        {
            if (abilities[i]->IsFly()) return true;
        }
        return false;
    }

    void ShowInfo()
    {
        cout << "Name: " << name << ", Side: " << GetSide()
            << ", Race: " << GetRace() << "\nAbilities: ";
        for (int i = 0; i < abilityCount; i++)
        {
            cout << abilities[i]->GetName() << "; ";
        }
        cout << "\n";
    }
};

class DarthVader : public SuperHero
{
public:
    DarthVader() : SuperHero("Darth Vader", new Evil(), new Human())
    {
        AddAbility(new ForceFly());
        AddAbility(new RedCrystal());
        AddAbility(new ForceStrength());
    }
};

class LukeSkywalker : public SuperHero
{
public:
    LukeSkywalker() : SuperHero("Luke Skywalker", new Good(), new Human())
    {
        AddAbility(new BlueCrystal());
        AddAbility(new ForceFly());
    }
};

class Yoda : public SuperHero
{
public:
    Yoda() : SuperHero("Yoda", new Good(), new Alien())
    {
        AddAbility(new BlueCrystal());
        AddAbility(new ForceFly());
        AddAbility(new ForceStrength());
    }
};

int main()
{
    DarthVader vader;
    LukeSkywalker luke;
    Yoda yoda;

    SuperHero* heroes[3] = { &vader, &luke, &yoda };

    cout << "All in general\n";
    for (int i = 0; i < 3; i++)
    {
        heroes[i]->ShowInfo();
        cout << "\n";
    }

    cout << "Fliers:\n";
    for (int i = 0; i < 3; i++)
    {
        if (heroes[i]->CanFly())
        {
            cout << heroes[i]->GetName() << " can fly!\n";
        }
    }

}