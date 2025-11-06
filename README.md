Week 3 Formative 1

Q1
cd Q1_disassembler
make
./disasm_tool /bin/ls

Q2
cd Q2_atm_asm
make
./atm

Q3
cd Q3_iot_monitor
python3 -m pip install --upgrade pip setuptools
python3 setup.py build_ext --inplace
python3 plot_iot.py

Q4
cd Q4_diary_crypto
make
./diary
pin 1234
