#ifndef MRUBY_XML_H
#define MRUBY_XML_H

#include <mruby.h>
#include <stdbool.h>
#include "ezxml.h"

typedef struct MRBEZXML {
  ezxml_t xml;
  bool root;
} mrb_ezxml;

void mrb_mruby_xml_gem_init(mrb_state* mrb);
void mrb_mruby_xml_gem_final(mrb_state* mrb);

#endif