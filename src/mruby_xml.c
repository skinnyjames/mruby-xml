#ifndef MRUBY_XML
#define MRUBY_XML

#include "mruby_xml.h"
#include <mruby/data.h>
#include <mruby/class.h>

static void mrb_xml_type_free(mrb_state* mrb, void* payload)
{
  mrb_ezxml* wrapper = (mrb_ezxml*)payload;
  if (wrapper->root)
  {
    ezxml_free((ezxml_t)wrapper->xml);
  }
}

static struct mrb_data_type mrb_xml_type = { "XML", mrb_xml_type_free };

mrb_ezxml* mrb_xml_get(mrb_state* mrb, mrb_value self)
{
  mrb_ezxml* wrapper = (mrb_ezxml*)DATA_PTR(self);
  if (!wrapper) {
    mrb_raise(mrb, E_ARGUMENT_ERROR , "uninitialized xml data") ;
  }

  return wrapper;
}

mrb_ezxml* mrb_ezxml_init(ezxml_t doc, bool root)
{
  mrb_ezxml* wrapper = malloc(sizeof(mrb_ezxml));
  wrapper->xml = doc;
  wrapper->root = root;
  return wrapper;
}

mrb_value mrb_xml_parse(mrb_state* mrb, mrb_value self)
{
  char* str;
  mrb_int len;
  mrb_get_args(mrb, "s", &str, &len);
  ezxml_t doc = ezxml_parse_str(str, (size_t)len);
  if (doc == NULL)
  {
    mrb_raise(mrb, E_STANDARD_ERROR, "could not parse xml document");
  }

  mrb_ezxml* wrapper = mrb_ezxml_init(doc, true);
  struct RClass* klass = mrb_class_get(mrb, "XML");
  mrb_value obj = mrb_obj_new(mrb, klass, 0, NULL);
  mrb_data_init(obj, wrapper, &mrb_xml_type);

  return obj;
}

mrb_value mrb_xml_child(mrb_state* mrb, mrb_value self)
{
  char* str;
  mrb_get_args(mrb, "z", &str);
  mrb_ezxml* wrapper = mrb_xml_get(mrb, self);
  ezxml_t child = ezxml_child(wrapper->xml, str);
  if (child == NULL) return mrb_nil_value();

  mrb_ezxml* child_wrapper = mrb_ezxml_init(child, false);
  struct RClass* klass = mrb_class_get(mrb, "XML");
  mrb_value obj = mrb_obj_new(mrb, klass, 0, NULL);
  mrb_data_init(obj, child_wrapper, &mrb_xml_type);
  return obj;
}

mrb_value mrb_xml_next(mrb_state* mrb, mrb_value self)
{
  mrb_ezxml* wrapper = mrb_xml_get(mrb, self);
  ezxml_t next = ezxml_next(wrapper->xml);

  if (next == NULL)
  {
    return mrb_nil_value();
  }

  mrb_ezxml* child_wrapper = mrb_ezxml_init(next, false);
  struct RClass* klass = mrb_class_get(mrb, "XML");
  mrb_value obj = mrb_obj_new(mrb, klass, 0, NULL);
  mrb_data_init(obj, child_wrapper, &mrb_xml_type);
  return obj;
}

mrb_value mrb_xml_text(mrb_state* mrb, mrb_value self)
{
  mrb_ezxml* wrapper = mrb_xml_get(mrb, self);
  const char* txt = ezxml_txt(wrapper->xml);
  return mrb_str_new_cstr(mrb, txt);
}

mrb_value mrb_xml_name(mrb_state* mrb, mrb_value self)
{
  mrb_ezxml* wrapper = mrb_xml_get(mrb, self);
  const char* name = ezxml_name(wrapper->xml);
  if (name == NULL) return mrb_nil_value();

  return mrb_str_new_cstr(mrb, name);
}

mrb_value mrb_xml_attr(mrb_state* mrb, mrb_value self)
{
  char* str;
  mrb_get_args(mrb, "z", &str);
  mrb_ezxml* wrapper = mrb_xml_get(mrb, self);

  const char* attr = ezxml_attr(wrapper->xml, str);
  if (attr == NULL) return mrb_nil_value();

  return mrb_str_new_cstr(mrb, attr);
}

void mrb_mruby_xml_gem_init(mrb_state* mrb)
{
  struct RClass* xml = mrb_define_class(mrb, "XML", mrb->object_class);
  MRB_SET_INSTANCE_TT(xml, MRB_TT_DATA);
  mrb_define_class_method(mrb, xml, "parse", mrb_xml_parse, MRB_ARGS_REQ(1));
  
  mrb_define_method(mrb, xml, "child", mrb_xml_child, MRB_ARGS_REQ(1));
  mrb_define_method(mrb, xml, "next", mrb_xml_next, MRB_ARGS_NONE());

  mrb_define_method(mrb, xml, "text", mrb_xml_text, MRB_ARGS_NONE());
  mrb_define_method(mrb, xml, "name", mrb_xml_name, MRB_ARGS_NONE());
  mrb_define_method(mrb, xml, "attr", mrb_xml_attr, MRB_ARGS_REQ(1));
}

void mrb_mruby_xml_gem_final(mrb_state* mrb)
{
}
#endif