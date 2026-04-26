#ifndef TL_H
#define TL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Forward declaration so the extension handler can use it
char* translate_tlist(const char* source);

char* translate_tlist(const char* source) {
    char* out = malloc(strlen(source) * 10 + 10240);
    char* src_copy = strdup(source);
    char* line = strtok(src_copy, "\n");
    char* dest = out;
    *dest = '\0';

    // 1. Inject Bootstrapper 
    // This now translates sub-modules before they are executed!
    dest += sprintf(dest, 
        "if (!global.TL_BOOT) {\n"
        "  global.TL_BOOT = true;\n"
        "  const fs = require('node:fs');\n"
        "  require.extensions['.tl'] = (module, filename) => {\n"
        "    let content = fs.readFileSync(filename, 'utf8');\n"
        "    // Basic translation for imported modules\n"
        "    content = content.replace(/extern\\s+/g, 'const ')\n"
        "                     .replace(/outln\\s*\\(/g, 'console.log(');\n"
        "    module._compile(content, filename);\n"
        "  };\n"
        "}\n"
        "try {\n"
    );

    while (line != NULL) {
        if (strncmp(line, "import std.", 11) == 0) {
            char mod[64]; sscanf(line + 11, "%[^;]", mod);
            dest += sprintf(dest, "const %s = require('node:%s');\n", mod, mod);
        } 
        else if (strncmp(line, "import ", 7) == 0) {
            char path[256], clean[256] = {0};
            sscanf(line + 7, "%[^;]", path);
            if (path[0] == '.' && path[1] == '.') sprintf(clean, "../%s", path + 2);
            else sprintf(clean, "./%s", path);
            int offset = (clean[1] == '.') ? 3 : 2;
            for (int i = offset; clean[i]; i++) if (clean[i] == '.') clean[i] = '/';
            char* var = strrchr(clean, '/');
            var = (var) ? var + 1 : clean;
            // Append .tl so the new extension handler catches it
            dest += sprintf(dest, "const %s = require('%s.tl');\n", var, clean);
        } 
        else {
            char temp[2048] = {0};
            char* t_ptr = temp;
            char* l_ptr = line;
            while (*l_ptr) {
                if (strncmp(l_ptr, "extern ", 7) == 0) { strcat(t_ptr, "const "); t_ptr += 6; l_ptr += 7; }
                else if (strncmp(l_ptr, "outln", 5) == 0) { strcat(t_ptr, "console.log"); t_ptr += 11; l_ptr += 5; }
                else { *t_ptr++ = *l_ptr++; }
            }
            dest += sprintf(dest, "%s\n", temp);
        }
        line = strtok(NULL, "\n");
    }

    dest += sprintf(dest, 
        "\n} catch (e) {\n"
        "  let type = e instanceof SyntaxError ? 'TL001' : 'TL002';\n"
        "  console.error(`error:${type}: ${e.message}`);\n"
        "}\n"
    );

    free(src_copy);
    return out;
}
#endif