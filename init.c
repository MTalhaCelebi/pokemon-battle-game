#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

void initializeTypes(Type Types[])
{
    FILE *fp = fopen("types.txt", "r");
    if (fp == NULL) 
    {
        printf("Error: types.txt could not be opened.\n");
        exit(1);
    } 
    for(int i = 0 ;i < TYPE_COUNT; i++)
    {
        // first line of a block name of the attacking type 
        fscanf(fp,"%29s",Types[i].name);

        // defending type and multiplier
        for (int  j = 0; j < TYPE_COUNT; j++){
            strcpy(Types[i].effects[j].atkName, Types[i].name);
            fscanf(fp,"%29s %f",Types[i].effects[j].defName,&Types[i].effects[j].multiplier);
        }
        // last effect: against "None", multiplier is always 1 
        strcpy(Types[i].effects[TYPE_COUNT].atkName,Types[i].name);
        strcpy(Types[i].effects[TYPE_COUNT].defName,"None");
        Types[i].effects[TYPE_COUNT].multiplier = 1.0f;
    }
    fclose(fp);
}
