"""Script para gerar web_index.h a partir de web/index.html."""
import os

script_dir = os.path.dirname(os.path.abspath(__file__))
html_path = os.path.join(script_dir, 'web', 'index.html')
header_path = os.path.join(script_dir, 'tvc_esp32', 'web_index.h')

with open(html_path, 'r', encoding='utf-8') as f:
    html = f.read()

header = '#ifndef WEB_INDEX_H\n#define WEB_INDEX_H\n\n'
header += 'const char INDEX_HTML[] = R"rawliteral('
header += html
header += ')rawliteral";\n\n#endif\n'

with open(header_path, 'w', encoding='utf-8') as f:
    f.write(header)

print(f'web_index.h regenerated successfully. Size: {len(header)} bytes')
