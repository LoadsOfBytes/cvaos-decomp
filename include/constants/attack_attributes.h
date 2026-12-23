#ifndef ATTACK_ATTRIBUTES_CONSTANTS_H
#define ATTACK_ATTRIBUTES_CONSTANTS_H

/*
 * Attributes of an attack: weapon and soul attackAttributes, attributes of the
 * contact damage of enemies, weakAttributes / resistAttributes in sEnemyData
 * and the resistances of the player. The first nine have a bestiary icon.
 * Attacks without the slash bit are blunt or purely magical. Bit 0x200 stays
 * numeric: only one attack of Arachne has it, its effect is not clear.
 */
#define ATTACK_ATTR_SLASH   0x0001 /* blades, spears, bullets and most enemy hits */
#define ATTACK_ATTR_FIRE    0x0002
#define ATTACK_ATTR_WATER   0x0004
#define ATTACK_ATTR_THUNDER 0x0008
#define ATTACK_ATTR_DARK    0x0010
#define ATTACK_ATTR_HOLY    0x0020
#define ATTACK_ATTR_POISON  0x0040 /* status attributes: STATUS_EFFECT_* << ATTACK_ATTR_STATUS_SHIFT */
#define ATTACK_ATTR_CURSE   0x0080
#define ATTACK_ATTR_PETRIFY 0x0100
#define ATTACK_ATTR_TIME_STOP       0x0400 /* resistAttributes only: not frozen by the time stop */
#define ATTACK_ATTR_HP_MP_SWAP      0x0800 /* swaps HP and MP of an enemy that is weak to it */
#define ATTACK_ATTR_HALF_DAMAGE     0x1000 /* weapons only: half of the attack value */
#define ATTACK_ATTR_KEPT_ON_LANDING 0x2000 /* weapons only: landing does not cancel the attack */

#define ATTACK_ATTR_ELEMENT_MASK 0x003F /* slash .. holy: change the damage */
#define ATTACK_ATTR_STATUS_MASK  0x0FC0 /* poison and up: stored in the enemy status */
#define ATTACK_ATTR_STATUS_SHIFT 6

#endif /* ATTACK_ATTRIBUTES_CONSTANTS_H */
