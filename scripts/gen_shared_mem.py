#!/usr/bin/env python3
import json
from pathlib import Path
from jinja2 import Template

TYPE_MAX = {
    "uint8_t": 255,
    "uint16_t": 65535,
    "uint32_t": 4294967295,
}

HEADER_TMPL = """/* Fichier genere automatiquement par scripts/gen_shared_mem.py - NE PAS EDITER */
#ifndef SHARED_MEM_H_
#define SHARED_MEM_H_

#include <stdint.h>
#include <stdbool.h>

void shm_init(void);
{% for v in variables %}
{{ v.type }} shm_get_{{ v.name }}(void);
bool shm_set_{{ v.name }}({{ v.type }} val);
{% endfor %}
#endif /* SHARED_MEM_H_ */
"""

SOURCE_TMPL = """/* Fichier genere automatiquement par scripts/gen_shared_mem.py - NE PAS EDITER */
#include "shared_mem.h"
#include "logger.h"

/* [REQ-MEM-004] Encapsulation stricte de la memoire partagee dans s_shm privee */
typedef struct {
{% for v in variables %}    {{ v.type }} {{ v.name }};
{% endfor %}} shared_memory_t;

static shared_memory_t s_shm;

/* [REQ-MEM-005] Initialisation automatique des variables partagees */
void shm_init(void)
{
{% for v in variables %}    s_shm.{{ v.name }} = ({{ v.type }}){{ v.init }}U;
{% endfor %}}
{% for idx, v in variables_enum %}
{{ v.type }} shm_get_{{ v.name }}(void)
{
    return s_shm.{{ v.name }};
}

/* [REQ-MEM-006] Controle de bornes [{{ v.min }}, {{ v.max }}] sur {{ v.name }} */
bool shm_set_{{ v.name }}({{ v.type }} val)
{
{% if v.cond %}    if ({{ v.cond }}) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, {{ idx }}U, (uint16_t)val);
        return false;
    }
{% endif %}    s_shm.{{ v.name }} = val;
    return true;
}
{% endfor %}"""

def main() -> None:
    root = Path(__file__).resolve().parent.parent
    cfg_path = root / "config" / "shared_vars.json"
    data = json.loads(cfg_path.read_text(encoding="utf-8"))
    variables = data["variables"]

    for v in variables:
        t = v["type"]
        is_unsigned = t.startswith("u")
        suffix = "U" if is_unsigned else ""
        conds = []
        if not (is_unsigned and v["min"] == 0):
            conds.append(f"(val < ({t}){v['min']}{suffix})")
        if not (is_unsigned and v["max"] >= TYPE_MAX.get(t, -1)):
            conds.append(f"(val > ({t}){v['max']}{suffix})")
        v["cond"] = " || ".join(conds)

    h_out = Template(HEADER_TMPL).render(variables=variables)
    c_out = Template(SOURCE_TMPL).render(
        variables=variables,
        variables_enum=list(enumerate(variables))
    )

    (root / "include" / "shared_mem.h").write_text(h_out, encoding="utf-8")
    (root / "src" / "shared_mem.c").write_text(c_out, encoding="utf-8")
    print(f"Generated shared_mem.h/.c ({len(variables)} variables)")

if __name__ == "__main__":
    main()
