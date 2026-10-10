"""Benign overflow evidence, never execute the overwritten command or a shell payload."""
import json
import os
import re
import subprocess
from pathlib import Path

def run(argv, data=None):
    p = subprocess.run(argv, input=data, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=30, env={**os.environ, 'ASAN_OPTIONS': 'detect_leaks=0:symbolize=0'})
    return {'command': argv, 'exit': p.returncode, 'output': p.stdout}

Path('/tmp/lab6-input').write_text('A'*48+'MARKER\n')
debug = run(['gdb', '-q', '-batch', '-x', 'debug.gdb', './original'])
asan = run(['./original-asan'], 'A'*80+'\n')
checks = []
for text in ('.\n', 'A'*80+'\n', ';echo MARKER\n', '-a\n', 'a\nb\n'):
    checks.append(run(['./fixed'], text))
report = {'variant': 4, 'student_digit': 0, 'gdb': debug, 'asan': asan, 'fixed': checks}
print(json.dumps(report, indent=2))
assert debug['exit'] == 0 and re.search(r':\s*"MARKER"', debug['output']), debug
assert 'heap-buffer-overflow' in asan['output'], asan
assert checks[0]['exit'] == 0
assert checks[1]['exit'] == 2
assert all(r['exit'] == 2 and 'cannot access' in r['output'] for r in checks[2:]), checks
for text in ('', '\n', 'A'*32+'\n'):
    boundary = run(['./fixed'], text)
    assert boundary['exit'] == 2, boundary
