#pragma once
#include "../Module.h"
#include "../ModuleCategory.h"
#include "../../config/CheckboxValue.h"
#include "../../config/ColorpickerValue.h"
#include "../../config/TextboxValue.h"
#include "../../config/IntSliderValue.h"
#include "../../util/globals.h"

static bool player_exp_mult = false;
static int player_exp_amnt = 1;
static bool trophy_mult = false;
static int trophy_amnt = 1;
static bool monkey_money_mult = false;
static int monkey_money_amnt = 1;
static bool tower_exp_mult = false;
static int tower_exp_amnt = 1;
static bool tower_cash_mult = false;
static int tower_cash_amnt = 1;

using add_tower_xp_sig = float(*)(Il2CppObject*, float);
static add_tower_xp_sig o_add_tower_xp = nullptr;

inline float hk_add_tower_xp(Il2CppObject* instance, float quantity)
{
    if (tower_exp_mult)
    {
        return o_add_tower_xp(instance, quantity * static_cast<float>(tower_exp_amnt));
    }
    return o_add_tower_xp(instance, quantity);
}

using add_tower_cash_sig = void(*)(Il2CppObject*, float);
static add_tower_cash_sig o_add_tower_cash = nullptr;

inline void hk_add_tower_cash(Il2CppObject* instance, float quantity)
{
    if (tower_cash_mult)
    {
        o_add_tower_cash(instance, quantity * static_cast<float>(tower_cash_amnt));
    }
    else
    {
        o_add_tower_cash(instance, quantity);
    }
}

using get_xp_sig = void(*)(Il2CppObject*, float);
static get_xp_sig o_get_xp = nullptr;

inline void hk_get_xp(Il2CppObject* instance, float xp)
{
    if (player_exp_mult)
    {
        o_get_xp(instance, xp * player_exp_amnt);
    }
    else
    {
        o_get_xp(instance, xp);
    }
}

using get_monkey_money_sig = void(*)(Il2CppObject*, int, Il2CppString*);
static get_monkey_money_sig o_get_monkey_money = nullptr;

inline void hk_get_monkey_money(Il2CppObject* instance, int money, Il2CppString* source)
{
    if (monkey_money_mult)
    {
        o_get_monkey_money(instance, money * monkey_money_amnt, source);
    }
    else
    {
        o_get_monkey_money(instance, money, source);
    }
}

using get_trophy_sig = void(*)(Il2CppObject*, int, Il2CppString*, Il2CppString*);
static get_trophy_sig o_get_trophy = nullptr;

inline void hk_get_trophy(Il2CppObject* instance, int money, Il2CppString* source, Il2CppString* transaction_id)
{
    if (trophy_mult)
    {
        o_get_trophy(instance, money * trophy_amnt, source, transaction_id);
    }
    else
    {
        o_get_trophy(instance, money, source, transaction_id);
    }
}

class MultiplierModule : Module
{
public:
    MultiplierModule() : Module("Multiplier", Unlocks)
    {
    }

    CheckboxValue* player_exp_multiplier = conf(new CheckboxValue(false, "Player XP Multiplier"));
    IntSliderValue* player_exp_amount = conf(new IntSliderValue(10, 2, 100, "Player XP Amount"));
    CheckboxValue* trophy_multiplier = conf(new CheckboxValue(false, "Tropthy Multiplier"));
    IntSliderValue* trophy_amount = conf(new IntSliderValue(10, 2, 100, "Trophy Amount"));
    CheckboxValue* monkey_money_multiplier = conf(new CheckboxValue(false, "Monkey Money Multiplier"));
    IntSliderValue* monkey_money_amount = conf(new IntSliderValue(10, 2, 100, "Monkey Money Amount"));
    CheckboxValue* tower_exp_multiplier = conf(new CheckboxValue(false, "Tower XP Multiplier"));
    IntSliderValue* tower_exp_amount = conf(new IntSliderValue(10, 2, 100, "Tower XP Amount"));
    CheckboxValue* tower_cash_multiplier = conf(new CheckboxValue(false, "Tower Cash Multiplier"));
    IntSliderValue* tower_cash_amount = conf(new IntSliderValue(10, 2, 100, "Cash Amount"));

    void draw_overlay(ImDrawList* draw_list) override
    {
        player_exp_mult = player_exp_multiplier->get_value();
        player_exp_amnt = player_exp_amount->get_value();
        trophy_mult = trophy_multiplier->get_value();
        trophy_amnt = trophy_amount->get_value();
        monkey_money_mult = monkey_money_multiplier->get_value();
        monkey_money_amnt = monkey_money_amount->get_value();
        tower_exp_mult = tower_exp_multiplier->get_value();
        tower_exp_amnt = tower_exp_amount->get_value();
        tower_cash_mult = tower_cash_multiplier->get_value();
        tower_cash_amnt = tower_cash_amount->get_value();
    }

    void application_update() override
    {
    }


    void init() override
    {
        const Il2CppImage* image = il2utils::resolve_image("Assembly-CSharp.dll");
        const Il2CppClass* tower = il2utils::resolve_class(image, "Assets.Scripts.Simulation.Towers",
                                                           "Tower");
        il2utils::hook_method(tower, "TransformXp", 1, hk_add_tower_xp, &o_add_tower_xp);
        il2utils::hook_method(tower, "AddPoppedCash", 1, hk_add_tower_cash, &o_add_tower_cash);

        const Il2CppClass* simulation = il2utils::resolve_class(image, "Assets.Scripts.Unity.Player", "Btd6Player");
        il2utils::hook_method(simulation, "GainPlayerXP", 1, hk_get_xp, &o_get_xp);
        il2utils::hook_method(simulation, "GainMonkeyMoney", 2, hk_get_monkey_money, &o_get_monkey_money);
        il2utils::hook_method(simulation, "GainTrophies", 3, hk_get_trophy, &o_get_trophy);
    }
};
