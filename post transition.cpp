#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct package {
    char* id;
    int weight;
} package;

typedef struct post_office {
    int packages_count;
    package* packages;
    int min_weight;
    int max_weight;
} post_office;

typedef struct town {
    char* name;
    int offices_count;
    post_office* offices;
} town;

/* ---------- REQUIRED FUNCTIONS ---------- */

void print_all_packages(town t) {
    printf("%s:\n", t.name);
    for (int i = 0; i < t.offices_count; i++) {
        printf("\t%d:\n", i);
        post_office office = t.offices[i];
        for (int j = 0; j < office.packages_count; j++) {
            printf("\t\t%s\n", office.packages[j].id);
        }
    }
}

void send_all_acceptable_packages(town* source, int source_office_index,
                                  town* target, int target_office_index)
{
    post_office *src = &source->offices[source_office_index];
    post_office *tgt = &target->offices[target_office_index];

    package *accepted = malloc(src->packages_count * sizeof(package));
    package *rejected = malloc(src->packages_count * sizeof(package));

    int ac = 0, rc = 0;

    for (int i = 0; i < src->packages_count; i++) {
        package p = src->packages[i];
        if (p.weight >= tgt->min_weight && p.weight <= tgt->max_weight)
            accepted[ac++] = p;
        else
            rejected[rc++] = p;
    }

    tgt->packages = realloc(tgt->packages, (tgt->packages_count + ac) * sizeof(package));
    for (int i = 0; i < ac; i++)
        tgt->packages[tgt->packages_count + i] = accepted[i];
    tgt->packages_count += ac;

    src->packages = realloc(src->packages, rc * sizeof(package));
    for (int i = 0; i < rc; i++)
        src->packages[i] = rejected[i];
    src->packages_count = rc;

    free(accepted);
    free(rejected);
}

town town_with_most_packages(town* towns, int towns_count) {
    int best_index = 0;
    int best_count = 0;

    for (int i = 0; i < towns_count; i++) {
        int total = 0;
        for (int j = 0; j < towns[i].offices_count; j++)
            total += towns[i].offices[j].packages_count;

        if (total > best_count) {
            best_count = total;
            best_index = i;
        }
    }

    return towns[best_index];
}

town* find_town(town* towns, int towns_count, char* name) {
    for (int i = 0; i < towns_count; i++) {
        if (strcmp(towns[i].name, name) == 0)
            return &towns[i];
    }
    return NULL; // guaranteed never happens
}

/* ---------- MAIN (INPUT + QUERY PROCESSING) ---------- */

int main() {
    int towns_count;
    scanf("%d", &towns_count);

    town* towns = malloc(towns_count * sizeof(town));

    for (int i = 0; i < towns_count; i++) {
        towns[i].name = malloc(1001);
        scanf("%s", towns[i].name);

        scanf("%d", &towns[i].offices_count);
        towns[i].offices = malloc(towns[i].offices_count * sizeof(post_office));

        for (int j = 0; j < towns[i].offices_count; j++) {
            post_office *office = &towns[i].offices[j];
            scanf("%d %d %d", &office->packages_count, &office->min_weight, &office->max_weight);

            office->packages = malloc(office->packages_count * sizeof(package));

            for (int k = 0; k < office->packages_count; k++) {
                office->packages[k].id = malloc(1001);
                scanf("%s", office->packages[k].id);
                scanf("%d", &office->packages[k].weight);
            }
        }
    }

    int queries;
    scanf("%d", &queries);

    while (queries--) {
        int type;
        scanf("%d", &type);

        if (type == 1) {
            char name[1001];
            scanf("%s", name);
            town* t = find_town(towns, towns_count, name);
            print_all_packages(*t);
        }
        else if (type == 2) {
            char town1[1001], town2[1001];
            int office1, office2;
            scanf("%s %d %s %d", town1, &office1, town2, &office2);

            town* t1 = find_town(towns, towns_count, town1);
            town* t2 = find_town(towns, towns_count, town2);

            send_all_acceptable_packages(t1, office1, t2, office2);
        }
        else if (type == 3) {
            town t = town_with_most_packages(towns, towns_count);
            printf("Town with the most number of packages is %s\n", t.name);
        }
    }

    return 0;
}

