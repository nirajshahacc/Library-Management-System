"""Run the compiled program inside a disposable directory."""
import subprocess
import sys
import tempfile
from pathlib import Path

exe = Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as folder:
    def run(commands, expected, code=0):
        result = subprocess.run([str(exe)], input=commands, text=True,
                                capture_output=True, cwd=folder, timeout=5)
        output = result.stdout + result.stderr
        assert result.returncode == code, output
        for text in expected:
            assert text in output, output

    run('x\n1\n0\n12z\n42\n\nThe "Map"\nN. Example\n1\n42\n0\n',
        ['whole number', '1-160', 'Saved.', 'ID already exists'])
    run('3\nmAp\n0\n', ['42 | The "Map" | N. Example'])
    run('4\n42\nAtlas\n\n0\n', ['Saved.'])
    run('3\nEXAMPLE\n5\n42\nn\n0\n', ['42 | Atlas | N. Example', 'Cancelled'])
    run('4\n42\nPartial\n', ['unfinished'])
    run('2\n5\n42\ny\n0\n', ['42 | Atlas | N. Example', 'Saved.'])
    run('2\n0\n', ['Catalogue empty'])
    path = Path(folder) / 'books.txt'
    for content in ['broken', '1 "A" "B"\n1 "C" "D"\n']:
        path.write_text(content)
        run('', ['Invalid or duplicate'], 1)
        assert path.read_text() == content
print('Catalogue checks passed.')
