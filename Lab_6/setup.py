from setuptools import setup, Extension

setup(
    name='subList',
    version='1.0',
    ext_modules=[Extension('subList', ['Source.cpp'])]
)