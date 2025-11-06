from setuptools import setup, Extension
setup(name="sensors", version="0.1.0", ext_modules=[Extension("sensors", ["sensors.c"])])
