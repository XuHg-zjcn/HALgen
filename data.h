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
#ifndef DATA_H
#define DATA_H

typedef struct s_RegItem RegItem;

struct s_RegItem{
  char *name;
  int bits;
  RegItem *next;
};

typedef struct{
  RegItem *first;
  RegItem *last;
}RegDesc;

typedef struct{
  char *name;
  int bits;
  RegDesc *desc;
}Register;


RegItem *regitem(char *name, int bits);
RegDesc *create_regdesc(RegItem *item);
RegDesc *regdesc_conn(RegDesc *a, RegDesc *b);
RegDesc *regdesc_pushback(RegDesc *desc, RegItem *item);
RegDesc *regdesc_pushfront(RegDesc *desc, RegItem *item);
Register *create_reg(char *name, int bits, RegDesc *desc);
Register *create_reg_left_cdot(char *name, int bits, RegDesc *desc);
Register *create_reg_mid_cdot(char *name, int bits, RegDesc *desc1, RegDesc *desc2);
Register *create_reg_right_cdot(char *name, int bits, RegDesc *desc);
void print_reg_bits_macro(char *Periph_name, Register *reg);

#endif
