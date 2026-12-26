import subprocess


def run(data):
    result = subprocess.run(['./patient_queue'], input=data, text=True,
                            capture_output=True, timeout=5, check=True)
    return result.stdout


out = run('2\n2\n1\nAni\n2\n2\n2\nBudi\n2\n3\n3\nCici\n3\n2\n4\n2\n4\n3\n4\n2\n4\n2\n5\n0\n')
assert out.index('Pasien diperiksa: Ani') < out.index('Pasien diperiksa: Budi')
assert 'Pasien diperiksa: Cici' in out and 'Antrean kosong.' in out
assert 'Nama: Ani | Ruang: Ruang Dokter Umum' in out
out = run('2\n1\n99\n2\n1\nAni\n2\n3\n1\n2\nBudi\n4\n3\n0\n')
assert 'Ruang layanan tidak tersedia' in out
assert 'ID sudah digunakan dalam antrean' in out
assert 'Pasien diperiksa: Budi' in out
out = run('2\n2\n1\n\nAni\n3\n2\n')
assert 'Input tidak boleh kosong' in out and 'Program selesai.' in out
print('Pengujian antrean FIFO, ruang terpisah, validasi, dan EOF lulus.')
