#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    char class[50];
    int min_damage;
    int max_damage;
    int min_mana;
    int max_mana;
} Spell;

typedef struct {
    char name[50];
    char magic_class[50];
    Spell spells[3];
    int hp;
    int mana;
    int alive;
    int total_damage;
    int total_mana;
    int recoveries;
} Wizard;

int random_between(int min, int max) {
    return min + rand() % (max - min + 1);
}

void load_spellbook(const char *filename, Spell spellbook[], int *spell_count) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error opening %s\n", filename);
        exit(1);
    }
    *spell_count = 0;
    while (fscanf(fp, "%[^,],%[^,],%d,%d,%d,%d\n",spellbook[*spell_count].name,spellbook[*spell_count].class,&spellbook[*spell_count].min_damage,&spellbook[*spell_count].max_damage,&spellbook[*spell_count].min_mana,&spellbook[*spell_count].max_mana) == 6) {
        (*spell_count)++;
    }
    fclose(fp);
}

void assign_spells(Wizard *wiz, Spell spellbook[], int spell_count) {
    int i;
	for ( i = 0; i < 3; i++) {
        int x = rand() % spell_count;
        wiz->spells[i] = spellbook[x];
    }
}

void duel(Wizard *attacker, Wizard *defender) {
    if (attacker->alive == 0) return;

    int spell_index = rand() % 3;
    Spell spell = attacker->spells[spell_index];
    int mana_cost = random_between(spell.min_mana, spell.max_mana);

    printf("%s casts %s on %s!\n", attacker->name, spell.name, defender->name);

    if (attacker->mana < mana_cost) {
        int recovery = random_between(10, 20);
        attacker->mana += recovery;
        attacker->recoveries++;
        printf("%s is low on mana and meditates...\n", attacker->name);
        printf("%s recovers %d mana. Current mana: %d\n", attacker->name, recovery, attacker->mana);
    } else {
        int damage = random_between(spell.min_damage, spell.max_damage);
        if (strcmp(attacker->magic_class, spell.class) == 0) {
            damage += 5;
        }
        defender->hp -= damage;
        attacker->mana -= mana_cost;
        attacker->total_damage += damage;
        attacker->total_mana += mana_cost;
        if (defender->hp <= 0) {
            defender->alive = 0;
            defender->hp = 0;
            printf("Damage: %d | %s's HP: %d | %s's Mana: %d\n",
                   damage, defender->name, defender->hp, attacker->name, attacker->mana);
            printf("--------------------------------------------------\n");
            printf("Winner: %s the %s Wizard!\n", attacker->name, attacker->magic_class);
            return;
        }

        printf("Damage: %d | %s's HP: %d | %s's Mana: %d\n",
               damage, defender->name, defender->hp, attacker->name, attacker->mana);
    }
    printf("--------------------------------------------------\n");

    if (defender->alive == 1) {
        duel(defender, attacker);
    }
}

int calculate_score(int stats[], int n) {
    if (n == 0){
        return 0;
    }
    if (n == 3){
        return stats[0] * 2 + calculate_score(stats, 2);
    }
    if (n == 2){
        return stats[1] + calculate_score(stats, 1);
    }
    return -3 * stats[2];
}

int main() {
    srand(time(NULL));

    Spell spellbook[10];
    int spell_count = 0;

    load_spellbook("spellbook.txt", spellbook, &spell_count);

    Wizard merlin = {"Merlin", "fire", {}, 100, 100, 1, 0, 0, 0};
    Wizard frostina = {"Frostina", "ice", {}, 100, 100, 1, 0, 0, 0};

    assign_spells(&merlin, spellbook, spell_count);
    assign_spells(&frostina, spellbook, spell_count);

    printf("Wizard Duel Begins: %s vs %s!\n", merlin.name, frostina.name);
    printf("--------------------------------------------------\n");

    duel(&merlin, &frostina);

    int stats1[3] = {merlin.total_damage, merlin.total_mana, merlin.recoveries};
    int stats2[3] = {frostina.total_damage, frostina.total_mana, frostina.recoveries};

    int score1 = calculate_score(stats1, 3);
    int score2 = calculate_score(stats2, 3);

    printf("Battle Summary:\n");
    printf("%s   -> Damage: %3d | Mana Spent: %3d | Recoveries: %3d | Score: %3d\n",
           merlin.name, stats1[0], stats1[1], stats1[2], score1);
    printf("%s -> Damage: %3d | Mana Spent: %3d | Recoveries: %3d | Score: %3d\n",
           frostina.name, stats2[0], stats2[1], stats2[2], score2);

    return 0;
}

