#!/bin/bash

mkdir TEST

cd TEST 

mkdir D1 D2 D3 

echo "Hello" > f1.txt 
echo "Hello There" > D1/f1.txt 
echo "Hello There" > D2/f1.txt 
echo "Hello" > D3/f1.txt 

echo "YEAH" > f2.txt 
echo "YEAH" > D1/f2.txt 
echo "YEAH" > D2/f2.txt 

echo "YO" > f3.txt
