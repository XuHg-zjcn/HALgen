/************************************************************************
 * data utils for `parse.y`
 * Copyright (C) 2025  Xu Ruijun
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 ************************************************************************/
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"


RegItem *regitem(char *name, int bits)
{
  RegItem *p = (RegItem *)malloc(sizeof(RegItem));
  p->name = name;
  p->bits = bits;
  p->next = NULL;
  return p;
}

RegDesc *create_regdesc(RegItem *item)
{
  RegDesc *p = (RegDesc *)malloc(sizeof(RegDesc));
  p->first = item;
  p->last = item;
  return p;
}

RegDesc *regdesc_conn(RegDesc *a, RegDesc *b)
{
  a->last->next = b->first;
  a->last = b->last;
  return a;
}

RegDesc *regdesc_pushback(RegDesc *desc, RegItem *item)
{
  desc->last->next = item;
  desc->last = item;
  return desc;
}

RegDesc *regdesc_pushfront(RegDesc *desc, RegItem *item)
{
  item->next = desc->first;
  desc->first = item;
  return desc;
}

int GetBits_regdesc(RegDesc *desc)
{
  int sum = 0;
  RegItem *item = desc->first;
  while(item != NULL){
    sum += item->bits;
    item = item->next;
  }
  return sum;
}

Register *create_reg(char *name, int bits, RegDesc *desc)
{
  Register *p = (Register *)malloc(sizeof(Register));
  p->name = name;
  p->bits = bits;
  p->desc = desc;
  return p;
}

Register *create_reg_left_cdot(char *name, int bits, RegDesc *desc)
{
  int bits_cdot = bits-GetBits_regdesc(desc);
  RegItem *item = regitem("resv", bits_cdot);
  desc = regdesc_pushfront(desc, item);
  return create_reg(name, bits, desc);
}

Register *create_reg_mid_cdot(char *name, int bits, RegDesc *desc1, RegDesc *desc2)
{ 
  int bits_cdot = bits-GetBits_regdesc(desc1)-GetBits_regdesc(desc2);
  RegItem *item = regitem("resv", bits_cdot);
  RegDesc *desc = regdesc_pushback(desc1, item);
  desc = regdesc_conn(desc, desc2);
  return create_reg(name, bits, desc);
}

Register *create_reg_right_cdot(char *name, int bits, RegDesc *desc)
{
  int bits_cdot = bits-GetBits_regdesc(desc);
  RegItem *item = regitem("resv", bits_cdot);
  desc = regdesc_pushback(desc, item);
  return create_reg(name, bits, desc);
}

Periph *create_periph(char *name, addr_t baseaddr)
{
  Periph *p = (Periph *)malloc(sizeof(Periph));
  p->name = name;
  p->baseaddr = baseaddr;
  p->mapcap = 64;
  p->regmap = (Register **)malloc(sizeof(Register *)*(p->mapcap));
  p->mapcount = 0;
  return p;
}

Periph *periph_addreg(Periph *p, Register *reg)
{
  if(p->mapcount >= p->mapcap){
    p->regmap = reallocarray(p->regmap, sizeof(Periph *), p->mapcap*2);
    if(p->regmap == NULL)
      abort();
    p->mapcap = p->mapcap*2;
  }
  p->regmap[p->mapcount++] = reg;
  return p;
}

void print_reg_bits_macro(char *Periph_name, Register *reg)
{
  char *buff = (char *)malloc(256);

  snprintf(buff, 256, "  Bit definition for %s_%s register  ", Periph_name, reg->name);
  int len_midstr = strnlen(buff, 256);
  int len_left = (78-len_midstr)/2;
  int len_right = 78-len_left-len_midstr;
  putchar('/');
  while(len_left-- > 0)
    putchar('*');
  printf("%s", buff);
  while(len_right-- > 0)
    putchar('*');
  printf("/\n");

  RegItem *item = reg->desc->first;
  int pos = reg->bits;
  while(item != NULL){
    pos -= item->bits;
    if(strcmp(item->name, "resv") != 0){
      printf("#define %s_%s_%s_Pos\t(%dU)\n",
             Periph_name, reg->name, item->name, pos);
      printf("#define %s_%s_%s_Msk\t(0x%XUL << %s_%s_%s_Pos)\n",
             Periph_name, reg->name, item->name,
             (1<<item->bits)-1,
	     Periph_name, reg->name, item->name);
      printf("#define %s_%s_%s\t%s_%s_%s_Msk\n",
             Periph_name, reg->name, item->name,
             Periph_name, reg->name, item->name);
      printf("\n");
    }
    item = item->next;
  }
  free(buff);
}

void print_periph_macro(Periph *periph)
{
  int len_mid = strlen(periph->name);
  int len_left = (76 - len_mid)/2;
  int len_right = 76 - len_left - len_mid;
  puts("/******************************************************************************/");
  puts("/*                                                                            */");
  printf("%s%*s%*s\n", "/*", len_left+len_mid, periph->name, len_right+2, "*/");
  puts("/*                                                                            */");
  puts("/******************************************************************************/");
  printf("\n");
  for(int i=0;i<periph->mapcount;i++){
    Register *reg = periph->regmap[i];
    print_reg_bits_macro(periph->name, reg);
  }
}

void print_periph_struct(Periph *periph)
{
  printf("typedef struct\n{\n");
  for(int i=0;i<periph->mapcount;i++){
    Register *reg = periph->regmap[i];
    printf("  __IO uint%d_t %s;\n", reg->bits, reg->name);
  }
  printf("} %s_TypeDef;\n", periph->name);
}
