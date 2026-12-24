# **why**

```
i been wearing food shirts for couple semesters now
and have come to realization that junk food shirt exhibits extra low efficacy at inducing food cravings
such effect can never be realized by static images
in fact when i asked gym dudes on discord after 1h convo in gym "did you notice my shirt"
they said "no"

now, what should i do to actually induce food craving in classmates and gym goers
real junk food of course

i been avoiding restaurants for years because i cant be bothered to compute macros
but with noble goal in mind
i finally got motivated enough to code calculator to find optimal food combo given goal macros
then i dumped kfc/mcd nutrition pdf as input

so i entered kfc first time in last decade today
and looked around to marvel at beautiful scenery
reminds me of a yt vid where some ifbb pro eats at some us restaurant called heart attack grill
is this what it feels like to put nlohmann benchmark numbers in your json lib repo readme
seriously, those coders have no shame

next semester im bringing kfc/mcd bags to class
```

# **what code does**

given list of food with nutrition value

and goal kcal, protein, carbs, fat

find food combo closest to goal

# **credit**

1. https://github.com/fastfloat/fast_float

2. https://github.com/jk-jeon/dragonbox

3. https://github.com/ifduyue/musl/tree/master/src/math

4. https://github.com/shibatch/sleef/blob/7df8e36/src/libm/sleefsp.c

5. https://github.com/shibatch/sleef/blob/7df8e36/src/libm/sleefdp.c

6. https://github.com/Quuxplusone/Xoshiro256ss

7. https://github.com/Tencent/ncnn/blob/master/src/layer/x86/sse_mathfun.h

8. https://github.com/Tencent/ncnn/blob/master/src/layer/x86/avx_mathfun.h

9. https://github.com/Tencent/ncnn/blob/master/src/layer/x86/avx512_mathfun.h

10. https://github.com/RJVB/MacSTL/blob/master/test/sse_mathfun.h

11. https://github.com/facebook/folly/blob/main/folly/Traits.h

12. https://github.com/swansontec/map-macro

13. https://www.scs.stanford.edu/~dm/blog/va-opt.html

14. https://github.com/ww898/utf-cpp

15. https://github.com/lucasg/Dependencies/blob/master/ClrPhlib/src/managed/Phlib.cpp

16. https://github.com/JustasMasiulis/inline_syscall

17. https://github.com/skelsec/SMBtest/blob/master/NTStatus.py

18. https://github.com/wine-mirror/wine/blob/master/include/ntstatus.h

19. https://www.foonathan.net/2020/09/move-forward

20. https://stackoverflow.com/a/62984543

21. https://github.com/winsiderss/phnt

# **how to compile**

you only have to compile code with 1 compiler, not all 3. my favorite is clang-cl

(`CMakeLists.txt` is only for producing debug build when pressing `F5` in `vscode`. for optimized build, run 1 of below 3 `.bat` files)

#### **msvc:**

1. download and install latest [visual studio preview community](https://visualstudio.microsoft.com/insiders/), install desktop c++

2. run `build-msvc-release64.bat`

    `build-msvc-release64.bat` uses `/arch:AVX512`, program will crash if your cpu does not run `avx512` code, in which case you need to change `/arch:AVX512` to something else

#### **clang-cl:**

1. download and install latest [visual studio preview community](https://visualstudio.microsoft.com/insiders/), install desktop c++

2. install latest [llvm](https://github.com/llvm/llvm-project/releases/)

3. run `build-llvm-release64.bat`

    `build-llvm-release64.bat` uses `-march=native`, meaning compiled `.exe` will be optimized for whatever cpu its compiled on, and it might crash when running on different cpu

#### **g++:**

1. build g++ from https://github.com/gcc-mirror/gcc (task is left as a exercise for reader)

2. run `build-gcc-release64.bat`

    `build-gcc-release64.bat` uses `-march=native`, meaning compiled `.exe` will be optimized for whatever cpu its compiled on, and it might crash when running on different cpu

# **how to use**

1. install x64 cpu, preferably [with avx512 and lots of cores](https://www.amazon.com/AMD-Threadripper-9995WX-Hexanonaconta-core-Processor/dp/B0FJ6K5H5V)
2. install windows10/windows11
3. compile code into `.exe` (see how to compile section)
4. put a `config.sjn` in same directory as `.exe` (thats the default config file location, or you can also specify config path via `argv[1]`)
5. execute `.exe`
6. edit and save `config.sjn`, `.exe` will reload config, and print updated solutions

![](images/compile.png)
![](images/run.png)

# **config file explained**

```c++
{
	max_solution_count:10//10 solutions will be displayed at max
	target
	{
		kcal         "1900 : 2000"//[1900 , 2000] ∋ total_kcal = protein(g) * 4(kcal/g) + carbs(g) * 4(kcal/g) + fat(g) * 9(kcal/g)
		sodium       "3000 : 6000"//[3000 , 6000] ∋ sodium
		protein_ratio"0.34 : 0.45"//[0.34 , 0.45] ∋ protein(g) * 4(kcal/g) / total_kcal
		carbs_ratio  "0.34 : 0.45"//[0.34 , 0.45] ∋ carbs  (g) * 4(kcal/g) / total_kcal
		fat_ratio    "0.24 : 0.30"//[0.24 , 0.30] ∋ fat    (g) * 9(kcal/g) / total_kcal
	}
	//do not put 0 kcal food here
	foods
	[
		//limit"min:max" means every result must contain [min, max] servings of this food, for example i want [6,12] fish oil in diet
		{ name"Swisse High Strength Fish Oil"                             limit"6:12"serving"1 capsule" kcal:15.8 protein:0.3   carbs:0.1   fat:1.6  sugar:0 saturated_fat:0.4 trans_fat:0 sodium:1 }
		//limit"n"       means every result must contain exactly n  servings of this food, for example i want exactly 1 gelatin in diet
		{ name"gelatin"                                                   limit"1"   serving"10 g"      kcal:35   protein:9 }
		{ name"ON Gold Whey Chocolate"                                    limit"0:2" serving"1 scoop"   kcal:119  protein:24    carbs:3     fat:1.5    sugar:1 saturated_fat:1 sodium:50 }
		{ name"Sanitarium Weet-Bix"                                       limit"0:7" serving"1 biscuit" kcal:55   protein:1.9   carbs:10.2  fat:0.2  sugar:0.45 saturated_fat:0.05 unsaturated_fat:0.15 trans_fat:0 sodium:42 }
		{ name"Morning Sun 97% Fat Free Fruit Muesli"                     limit"0"   serving"10 g"      kcal:34.65583 protein:1.02  carbs:6.54 fat:0.19  sugar:1.11 saturated_fat:0.04 trans_fat:0 sodium:1.2 }
		//split:n        means every result can contain 1/n*integer servings of this food, for example, results can contain 110g of biltong. note that limit here means 0:40 / split servings, so maximum is 400g not 4000g
		{ name"Barbell Biltong Chilli"                          split:10 limit"0:40" serving"100 g"     kcal:392  protein:44.5  carbs:1.5   fat:23.2 sugar:0.1 saturated_fat:9.4 unsaturated_fat:12.9 trans_fat:0.9 sodium:890 }
		{ name"Coles Hot Roast Chicken (No Stuffing)"           split:10             serving"100 g"     kcal:161  protein:24.5  carbs:0.3  fat:6.9   sugar:0.2 saturated_fat:2.0                                    sodium:450 }
		{ name"Coles Beef Massaman Curry & Rice"                           serving"1 meal"    kcal:556  protein:32.2  carbs:65.5  fat:17.9 sugar:4.9 saturated_fat:9.45 trans_fat:0.35 sodium:560 }
		{ name"Coles Black Bean Chicken & Egg Fried Rice"                  serving"1 meal"    kcal:343  protein:24.9  carbs:51.8  fat:3.5  sugar:5.95 saturated_fat:0.7 trans_fat:0.35 sodium:770 }
		{ name"Coles Thai Green Chicken Curry & Rice"                      serving"1 meal"    kcal:427  protein:26.6  carbs:52.5  fat:11.6 sugar:0.35 saturated_fat:8.4 trans_fat:0.35 sodium:630 }
		{ name"Coles Thai Red Chicken Curry & Rice"                        serving"1 meal"    kcal:400  protein:23.1  carbs:52.1  fat:10.5 sugar:5.25 saturated_fat:7.0 trans_fat:0.35 sodium:665 }
		{ name"Coles Special Fried Rice"                                   serving"1 meal"    kcal:489  protein:29.4  carbs:57.4  fat:14.3 sugar:5.95 saturated_fat:3.85 trans_fat:0.35 sodium:665 }
		{ name"Coles Vegan Vegetable Tikka Masala & Rice"                  serving"1 meal"    kcal:466  protein:13.3  carbs:72.1  fat:12.6 sugar:6.3 saturated_fat:2.8 trans_fat:0.35 sodium:455 }
		{ name"Coles Sweet & Sour Chicken & Rice"                          serving"1 meal"    kcal:378  protein:25.2  carbs:56.4  fat:3.15 sugar:11.9 saturated_fat:0.7 trans_fat:0.35 sodium:595 }
		{ name"Coles Chicken Biryani"                                      serving"1 meal"    kcal:383  protein:15.8  carbs:52.9  fat:10.2 sugar:2.45 saturated_fat:1.4 trans_fat:0.35 sodium:805 }
		{ name"Coles Lamb Rogan Josh & Rice"                               serving"1 meal"    kcal:437  protein:23.8  carbs:59.5  fat:9.8  sugar:4.2 saturated_fat:2.45 trans_fat:0.35 sodium:560 }
		{ name"Coles Chicken Singapore Noodle"                             serving"1 meal"    kcal:462  protein:25.6  carbs:47.6  fat:17.9 sugar:2.45 saturated_fat:8.05 trans_fat:0.35 sodium:455 }
		{ name"Coles Chicken Satay"                                        serving"1 meal"    kcal:515  protein:39.2  carbs:28.4  fat:24.1 sugar:7 saturated_fat:11.2 trans_fat:0.035 sodium:921 }
		{ name"Coles Chilli Con Carne & Rice"                              serving"1 meal"    kcal:378  protein:16.8  carbs:51.5  fat:8.75 sugar:4.55 saturated_fat:4.2 trans_fat:0.35 sodium:595 }
		{ name"Coles Chicken Tikka Masala & Rice"                          serving"1 meal"    kcal:513  protein:26.3  carbs:58.1  fat:18.6 sugar:8.75 saturated_fat:8.4 trans_fat:0.7 sodium:560 }
		//for kfc/mcd you can ask llm to dump their nutrition pdf into config.sjn, note that each country can have different menus, so make sure you specify location in prompt
		{ name"KFC Doom Burger"                                            serving"1 serve (235 g)"  kcal:538  protein:28.3  carbs:44.6  fat:27.2 sugar:10.8 saturated_fat:4.8 sodium:1510 }
		{ name"KFC Doom Original Crispy Burger"                            serving"1 serve (233 g)"  kcal:538  protein:26.9  carbs:46.1  fat:26.9 sugar:10.7 saturated_fat:4.5 sodium:1341 }
		{ name"KFC 3 Doom Drip'd Wings"                                    serving"1 serve (164 g)"  kcal:472  protein:23    carbs:34    fat:27.7 sugar:18.5 saturated_fat:4.9 sodium:942 }
		{ name"KFC Doom Loaded Chips"                                      serving"1 serve (368 g)"  kcal:992  protein:22.8  carbs:115.6 fat:49.1 sugar:22.1 saturated_fat:4.5 sodium:2531 }
		{ name"KFC Original Crispy Burger"                                 serving"1 serve (183 g)"  kcal:448  protein:24.7  carbs:35.9  fat:22.3 sugar:4.3 saturated_fat:2.1 sodium:776 }
		{ name"KFC Original Crispy Bacon & Cheese Burger"                  serving"1 serve (215 g)"  kcal:570  protein:31.6  carbs:36.2  fat:32.8 sugar:4.7 saturated_fat:6.1 sodium:1178 }
		{ name"KFC Original Crispy BBQ Bacon Stacker Burger"               serving"1 serve (331 g)"  kcal:843  protein:55    carbs:51.5  fat:45.8 sugar:9 saturated_fat:8.6 sodium:1964 }
		{ name"KFC Double Tender Burger"                                   serving"1 serve (207 g)"  kcal:522  protein:28.8  carbs:37.4  fat:28.1 sugar:4.2 saturated_fat:2.6 sodium:1490 }
		{ name"KFC Zinger Burger"                                          serving"1 serve (185 g)"  kcal:448  protein:26.2  carbs:34.4  fat:22.5 sugar:4.4 saturated_fat:2.3 sodium:944 }
		{ name"KFC Zinger Bacon & Cheese Burger"                           serving"1 serve (219 g)"  kcal:549  protein:33.1  carbs:36.2  fat:30   sugar:5.7 saturated_fat:6.2 sodium:1384 }
		{ name"KFC Zinger Stacker Burger"                                  serving"1 serve (312 g)"  kcal:737  protein:51.2  carbs:48.8  fat:37.3 sugar:9.3 saturated_fat:8 sodium:1996 }
		{ name"KFC Zinger Crunch Burger"                                   serving"1 serve (244 g)"  kcal:568  protein:29.7  carbs:45.2  fat:29.3 sugar:8.2 saturated_fat:4.8 sodium:1231 }
		{ name"KFC 3 Original Tenders Dip'd"                               serving"1 serve (224 g)"  kcal:546  protein:35    carbs:29.3  fat:32.1 sugar:9.1 saturated_fat:3.3 sodium:2241 }
		{ name"KFC 5 Original Tenders Dip'd"                               serving"1 serve (338 g)"  kcal:815  protein:57.8  carbs:41.6  fat:46.3 sugar:9.3 saturated_fat:4.8 sodium:3438 }
		{ name"KFC 1 Original Tender"                                      serving"1 serve (57 g)"   kcal:135  protein:11.4  carbs:6.2   fat:7.1  sugar:0.1 saturated_fat:0.7 sodium:598 }
		{ name"KFC 3 Pieces Wicked Boneless"                               serving"1 serve (144 g)"  kcal:343  protein:28.2  carbs:18.4  fat:17.3 sugar:0.3 saturated_fat:2.2 sodium:1103 }
		{ name"KFC 6 Pieces Wicked Boneless"                               serving"1 serve (288 g)"  kcal:685  protein:56.4  carbs:36.9  fat:34.6 sugar:0.6 saturated_fat:4.3 sodium:2206 }
		{ name"KFC 1 Piece of Chicken"                                     serving"1 serve (87 g)"   kcal:235  protein:20.4  carbs:7.2   fat:13.9 sugar:0.2 saturated_fat:2.6 sodium:407 }
		{ name"KFC 3 Pieces of Chicken"                                    serving"1 serve (260 g)"  kcal:705  protein:61.2  carbs:21.5  fat:41.8 sugar:0.5 saturated_fat:7.8 sodium:1220 }
		{ name"KFC 6 Pieces of Chicken"                                    serving"1 serve (519 g)"  kcal:1410 protein:122.5 carbs:43.1  fat:83.6 sugar:1 saturated_fat:15.6 sodium:2439 }
		{ name"KFC 21 Pieces of Chicken"                                   serving"1 serve (1817 g)" kcal:4936 protein:428.7 carbs:150.8 fat:292.5 sugar:3.6 saturated_fat:54.5 sodium:8538 }
		{ name"KFC Original Crispy Fillet Piece"                           serving"1 serve (95 g)"   kcal:224  protein:18.9  carbs:10.5  fat:11.8 sugar:0.3 saturated_fat:1.1 sodium:510 }
		{ name"KFC Zinger Fillet Piece"                                    serving"1 serve (97 g)"   kcal:224  protein:20.4  carbs:9.1   fat:12   sugar:0.4 saturated_fat:1.4 sodium:679 }
		{ name"KFC Snack Popcorn Chicken"                                  serving"1 serve (70 g)"   kcal:241  protein:11.8  carbs:14.8  fat:15   sugar:0.4 saturated_fat:1.5 sodium:577 }
		{ name"KFC Regular Popcorn Chicken"                                serving"1 serve (114 g)"  kcal:393  protein:19.3  carbs:24.2  fat:24.4 sugar:0.7 saturated_fat:2.4 sodium:939 }
		{ name"KFC Maxi Popcorn Chicken"                                   serving"1 serve (209 g)"  kcal:720  protein:35.3  carbs:44.3  fat:44.7 sugar:1.3 saturated_fat:4.4 sodium:1722 }
		{ name"KFC 3 Wicked Wings"                                         serving"1 serve (124 g)"  kcal:389  protein:22.6  carbs:13.9  fat:27.3 sugar:1.2 saturated_fat:4.8 sodium:698 }
		{ name"KFC 6 Wicked Wings"                                         serving"1 serve (248 g)"  kcal:779  protein:45.1  carbs:27.8  fat:54.5 sugar:2.5 saturated_fat:9.7 sodium:1395 }
		{ name"KFC 10 Wicked Wings"                                        serving"1 serve (413 g)"  kcal:1298 protein:75.2  carbs:46.3  fat:90.9 sugar:4.1 saturated_fat:16.1 sodium:2325 }
		{ name"KFC 3 Nuggets"                                              serving"1 serve (48 g)"   kcal:125  protein:8     carbs:6     fat:7.7  sugar:0.1 saturated_fat:1.2 sodium:296 }
		{ name"KFC 6 Nuggets"                                              serving"1 serve (125 g)"  kcal:311  protein:16.2  carbs:25.9  fat:15.7 sugar:11.1 saturated_fat:2.3 sodium:765 }
		{ name"KFC 10 Nuggets"                                             serving"1 serve (218 g)"  kcal:539  protein:27    carbs:47.8  fat:26.3 sugar:22.2 saturated_fat:3.9 sodium:1333 }
		{ name"KFC Regular Chips"                                          serving"1 serve (120 g)"  kcal:283  protein:4.4   carbs:40.6  fat:11.5 sugar:3.9 saturated_fat:1.1 sodium:633 }
		{ name"KFC Original Pepper Mayo Slider"                            serving"1 serve (115 g)"  kcal:305  protein:14.9  carbs:25.7  fat:15.6 sugar:2.6 saturated_fat:1.9 sodium:782 }
		{ name"KFC Original BBQ Slider"                                    serving"1 serve (116 g)"  kcal:278  protein:14.9  carbs:29.4  fat:10.8 sugar:6 saturated_fat:1.6 sodium:807 }
		{ name"KFC Original Supercharged Slider"                           serving"1 serve (116 g)"  kcal:294  protein:14.9  carbs:26.4  fat:14.1 sugar:3 saturated_fat:1.8 sodium:801 }
		{ name"KFC Double Chocolate Mousse"                                serving"1 serve (92 g)"   kcal:356  protein:2.8   carbs:19.8  fat:29.9 sugar:16.8 saturated_fat:21.4 sodium:22 }
		{ name"KFC Zinger Protein Bowl"                                    serving"1 serve (359 g)"  kcal:552  protein:44    carbs:27.6  fat:28.9 sugar:9.8 saturated_fat:2.8 sodium:1531 }
		{ name"KFC Zinger Crunch Twister"                                  serving"1 serve (270 g)"  kcal:582  protein:27.4  carbs:53.4  fat:27.9 sugar:7 saturated_fat:4.8 sodium:1159 }
		{ name"KFC Original Crunch Twister"                                serving"1 serve (275 g)"  kcal:589  protein:29    carbs:48.9  fat:30   sugar:5.7 saturated_fat:4.8 sodium:1604 }
		{ name"KFC Zinger Crunch Bowl"                                     serving"1 serve (278 g)"  kcal:415  protein:23.2  carbs:27.5  fat:23.2 sugar:10 saturated_fat:2.2 sodium:988 }
		{ name"KFC Original Tenders Crunch Bowl"                           serving"1 serve (293 g)"  kcal:475  protein:25.5  carbs:29.3  fat:27.8 sugar:8.8 saturated_fat:2.5 sodium:1470 }
		{ name"KFC Large Chips"                                            serving"1 serve (240 g)"  kcal:567  protein:8.9   carbs:81.1  fat:23   sugar:7.1 saturated_fat:2.2 sodium:1155 }
		{ name"KFC Crunchy Jalapeno Slaw"                                  serving"1 serve (181 g)"  kcal:192  protein:2.8   carbs:18.4  fat:11.2 sugar:9.6 saturated_fat:0.9 sodium:309 }
		{ name"KFC Large Potato & Gravy"                                   serving"1 serve (450 g)"  kcal:261  protein:7.7   carbs:49.1  fat:3.6  sugar:3.2 saturated_fat:0.5 sodium:2178 }
		{ name"KFC Regular Potato & Gravy"                                 serving"1 serve (110 g)"  kcal:64   protein:1.9   carbs:12    fat:0.9  sugar:0.8 saturated_fat:0.1 sodium:532 }
		{ name"KFC Large Coleslaw"                                         serving"1 serve (450 g)"  kcal:380  protein:4.5   carbs:58.1  fat:14   sugar:43.2 saturated_fat:1.4 sodium:706 }
		{ name"KFC Regular Coleslaw"                                       serving"1 serve (110 g)"  kcal:93   protein:1.1   carbs:14.1  fat:3.4  sugar:10.6 saturated_fat:0.3 sodium:173 }
		{ name"KFC Dinner Roll"                                            serving"1 serve (39 g)"   kcal:107  protein:4     carbs:16.5  fat:2.4  sugar:2.8 saturated_fat:0.3 sodium:129 }
		{ name"KFC Pickle Sauce Dunk Tub"                                  serving"1 serve (130 g)"  kcal:759  protein:0.4   carbs:12.2  fat:79.7 sugar:8.5 saturated_fat:6.3 sodium:793 }
		{ name"KFC Regular Gravy"                                          serving"1 serve (110 g)"  kcal:51   protein:1.8   carbs:8.3   fat:1.2  sugar:0.9 saturated_fat:0.1 sodium:695 }
		{ name"KFC Liquid Gold Dip"                                        serving"1 serve (24 g)"   kcal:98   protein:0.3   carbs:1.5   fat:10.3 sugar:1 saturated_fat:0.8 sodium:192 }
		{ name"KFC Doom Dust"                                              serving"1 serve (4 g)"    kcal:12   protein:0.2   carbs:2.5   fat:0.1  sugar:1.3 saturated_fat:0 sodium:348 }
		{ name"KFC Creamy Garlic Dip"                                      serving"1 serve (24 g)"   kcal:115  protein:0.5   carbs:3.9   fat:11   sugar:1.4 saturated_fat:0.9 sodium:100 }
		{ name"KFC Korean BBQ Dip"                                         serving"1 serve (29 g)"   kcal:45   protein:0.6   carbs:9.4   fat:0.5  sugar:7.8 saturated_fat:0.3 sodium:253 }
		{ name"KFC Smoky Maple Dip"                                        serving"1 serve (29 g)"   kcal:55   protein:0.3   carbs:13.3  fat:0.3  sugar:11.1 saturated_fat:0.3 sodium:127 }
		{ name"KFC Saucy Tomato Dip"                                       serving"1 serve (29 g)"   kcal:35   protein:0.5   carbs:8.1   fat:0.1  sugar:7.1 saturated_fat:0 sodium:255 }
		{ name"KFC Supercharged Dip"                                       serving"1 serve (25 g)"   kcal:105  protein:0.4   carbs:4.2   fat:9.8  sugar:3 saturated_fat:0.8 sodium:185 }
		{ name"KFC Sweet & Sour Dip"                                       serving"1 serve (29 g)"   kcal:60   protein:0.1   carbs:13.9  fat:0.4  sugar:10.8 saturated_fat:0 sodium:174 }
		{ name"KFC Texas BBQ Dip"                                          serving"1 serve (31 g)"   kcal:52   protein:0.3   carbs:12.4  fat:0.3  sugar:10.5 saturated_fat:0.3 sodium:313 }
		{ name"KFC Chimichurri Ranch Dip"                                  serving"1 serve (24 g)"   kcal:112  protein:0.5   carbs:2.9   fat:11.1 sugar:2 saturated_fat:1 sodium:112 }
		{ name"KFC Honey Mustard Dip"                                      serving"1 serve (25 g)"   kcal:118  protein:0.6   carbs:4.3   fat:11.1 sugar:3.8 saturated_fat:0.9 sodium:195 }
		{ name"KFC Hot Honey Habanero Dip"                                 serving"1 serve (33 g)"   kcal:65   protein:0.3   carbs:15.8  fat:0.3  sugar:13.6 saturated_fat:0.3 sodium:190 }
	]
	ratios
	[
		//because Sanitarium Weet-Bix is choking hazard
		{ numerator"Sanitarium Weet-Bix"                   denominator"ON Gold Whey Chocolate" ratio"0:4 " }//"Sanitarium Weet-Bix"                   / "ON Gold Whey Chocolate" ∈ [0,  4]
		{ numerator"Morning Sun 97% Fat Free Fruit Muesli" denominator"ON Gold Whey Chocolate" ratio"0:10" }//"Morning Sun 97% Fat Free Fruit Muesli" / "ON Gold Whey Chocolate" ∈ [0, 10]
	]
}
```

# **output**

the lower the score, the closer solution is to goal macros

because output is `stdout`, results are sorted worst to best, so i dont have to scroll up to see best result

if you want results sorted best to worst

change

```c++
const DynamicArray<FoodOptimizer::Solution<T>> solutions{ FoodOptimizer::solve<Greater>(config) };
```

into

```c++
const DynamicArray<FoodOptimizer::Solution<T>> solutions{ FoodOptimizer::solve<Less>(config) };
```

```c++
Found 10 solutions in 5031.613652770705ms
|        Solution[0] = 0.00960447685520898|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                    total|               |1959.0|5173.0|( 37.5%) 183.5|( 37.5%) 183.6|( 25.0%) 54.5| 52.7|   16.1|     37.3|      1.1|
|                                  gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|    Coles Hot Roast Chicken (No Stuffing)|          180 g| 289.8| 810.0|          44.0|           0.5|         12.4|  0.4|    3.6|      8.8|         |
|                   Barbell Biltong Chilli|           40 g| 156.8| 356.0|          17.8|           0.6|          9.3|  0.0|    3.8|      5.1|      0.4|
|            Swisse High Strength Fish Oil|      8 capsule| 126.4|   8.0|           2.4|           0.8|         12.6|  0.0|    3.2|      9.5|      0.0|
|                   ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|                            KFC 3 Nuggets| 1 serve (48 g)| 125.0| 296.0|           8.0|           6.0|          7.7|  0.1|    1.2|      6.5|         |
|Coles Black Bean Chicken & Egg Fried Rice|         2 meal| 686.0|1540.0|          50.5|         105.0|          7.1| 12.1|    1.4|      5.0|      0.7|
|                        KFC Regular Gravy|1 serve (110 g)|  51.0| 695.0|           1.8|           8.3|          1.2|  0.9|    0.1|      1.1|         |
|                      Sanitarium Weet-Bix|      1 biscuit|  55.0|  42.0|           2.1|          11.2|          0.2|  0.5|    0.1|      0.2|      0.0|
|                            KFC Doom Dust|  2 serve (8 g)|  24.0| 696.0|           0.4|           5.1|          0.2|  2.7|    0.0|      0.2|         |
|                        KFC Texas BBQ Dip| 1 serve (31 g)|  52.0| 313.0|           0.3|          12.1|          0.3| 10.2|    0.3|      0.0|         |
|                      KFC Smoky Maple Dip| 1 serve (29 g)|  55.0| 127.0|           0.3|          12.8|          0.3| 10.7|    0.3|      0.0|         |
|               KFC Hot Honey Habanero Dip| 1 serve (33 g)|  65.0| 190.0|           0.3|          15.3|          0.3| 13.2|    0.3|      0.0|         |
|       Solution[1] = 0.008221640662013023|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                    total|               |1959.0|5475.0|( 37.5%) 183.6|( 37.5%) 183.6|( 25.0%) 54.5| 76.6|   14.0|     40.2|      0.4|
|                                  gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|    Coles Hot Roast Chicken (No Stuffing)|          320 g| 515.2|1440.0|          78.3|           1.0|         22.0|  0.6|    6.4|     15.7|         |
|            Swisse High Strength Fish Oil|      6 capsule|  94.8|   6.0|           1.8|           0.6|          9.5|  0.0|    2.4|      7.1|      0.0|
|                   ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|         KFC Original Supercharged Slider|1 serve (116 g)| 294.0| 801.0|          15.0|          26.6|         14.2|  3.0|    1.8|     12.4|         |
|Coles Black Bean Chicken & Egg Fried Rice|         1 meal| 343.0| 770.0|          25.2|          52.5|          3.5|  6.0|    0.7|      2.5|      0.4|
|               KFC Regular Potato & Gravy|1 serve (110 g)|  64.0| 532.0|           1.9|          12.1|          0.9|  0.8|    0.1|      0.8|         |
|                      Sanitarium Weet-Bix|      1 biscuit|  55.0|  42.0|           2.1|          11.2|          0.2|  0.5|    0.1|      0.2|      0.0|
|                     KFC Saucy Tomato Dip|6 serve (174 g)| 210.0|1530.0|           3.0|          48.2|          0.6| 42.2|    0.0|      0.6|         |
|                      KFC Smoky Maple Dip| 2 serve (58 g)| 110.0| 254.0|           0.6|          25.6|          0.6| 21.4|    0.6|      0.0|         |
|   Solution[2] = 0.007126011510605638|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                total|               |1959.0|5579.0|( 37.5%) 183.6|( 37.5%) 183.6|( 25.0%) 54.5|111.4|   17.5|     36.9|      0.1|
|                              gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|Coles Hot Roast Chicken (No Stuffing)|          440 g| 708.4|1980.0|         107.6|           1.3|         30.3|  0.9|    8.8|     21.5|         |
|               Barbell Biltong Chilli|           10 g|  39.2|  89.0|           4.4|           0.1|          2.3|  0.0|    0.9|      1.3|      0.1|
|        Swisse High Strength Fish Oil|      8 capsule| 126.4|   8.0|           2.4|           0.8|         12.6|  0.0|    3.2|      9.5|      0.0|
|               ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|                    KFC Regular Gravy|2 serve (220 g)| 102.0|1390.0|           3.6|          16.5|          2.4|  1.8|    0.2|      2.2|         |
|                  Sanitarium Weet-Bix|      3 biscuit| 165.0| 126.0|           6.2|          33.5|          0.7|  1.5|    0.2|      0.5|      0.0|
|                   KFC Korean BBQ Dip| 2 serve (58 g)|  90.0| 506.0|           1.2|          19.0|          1.0| 15.8|    0.6|      0.4|         |
|                 KFC Saucy Tomato Dip| 1 serve (29 g)|  35.0| 255.0|           0.5|           8.0|          0.1|  7.0|    0.0|      0.1|         |
|                  KFC Smoky Maple Dip| 3 serve (87 g)| 165.0| 381.0|           0.9|          38.4|          0.9| 32.1|    0.9|      0.0|         |
|                 KFC Sweet & Sour Dip| 1 serve (29 g)|  60.0| 174.0|           0.1|          14.0|          0.4| 10.9|    0.0|      0.4|         |
|           KFC Hot Honey Habanero Dip| 3 serve (99 g)| 195.0| 570.0|           0.9|          45.9|          0.9| 39.5|    0.9|      0.0|         |
|       Solution[3] = 0.006264001281055518|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                    total|               |1959.0|5113.0|( 37.5%) 183.6|( 37.5%) 183.6|( 25.0%) 54.5| 59.4|   21.3|     32.4|      0.8|
|                                  gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|    Coles Hot Roast Chicken (No Stuffing)|          260 g| 418.6|1170.0|          63.6|           0.8|         17.9|  0.5|    5.2|     12.7|         |
|                   Barbell Biltong Chilli|           10 g|  39.2|  89.0|           4.4|           0.1|          2.3|  0.0|    0.9|      1.3|      0.1|
|            Swisse High Strength Fish Oil|      9 capsule| 142.2|   9.0|           2.7|           0.9|         14.2|  0.0|    3.6|     10.7|      0.0|
|                   ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|    Coles Thai Green Chicken Curry & Rice|         1 meal| 427.0| 630.0|          27.0|          53.3|         11.8|  0.4|    8.5|      2.9|      0.4|
|Coles Black Bean Chicken & Egg Fried Rice|         1 meal| 343.0| 770.0|          25.2|          52.5|          3.5|  6.0|    0.7|      2.5|      0.4|
|               KFC Regular Potato & Gravy|1 serve (110 g)|  64.0| 532.0|           1.9|          12.1|          0.9|  0.8|    0.1|      0.8|         |
|                            KFC Doom Dust|  1 serve (4 g)|  12.0| 348.0|           0.2|           2.6|          0.1|  1.3|    0.0|      0.1|         |
|                     KFC Saucy Tomato Dip|5 serve (145 g)| 175.0|1275.0|           2.5|          40.2|          0.5| 35.2|    0.0|      0.5|         |
|               KFC Hot Honey Habanero Dip| 1 serve (33 g)|  65.0| 190.0|           0.3|          15.3|          0.3| 13.2|    0.3|      0.0|         |
|  Solution[4] = 0.0061809335529677606|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                total|               |1959.0|5292.0|( 37.5%) 183.6|( 37.5%) 183.5|( 25.0%) 54.5| 89.4|   15.1|     39.0|      0.4|
|                              gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|Coles Hot Roast Chicken (No Stuffing)|          340 g| 547.4|1530.0|          83.1|           1.0|         23.4|  0.7|    6.8|     16.6|         |
|        Swisse High Strength Fish Oil|      7 capsule| 110.6|   7.0|           2.1|           0.7|         11.1|  0.0|    2.8|      8.3|      0.0|
|               ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|                        KFC 3 Nuggets| 1 serve (48 g)| 125.0| 296.0|           8.0|           6.0|          7.7|  0.1|    1.2|      6.5|         |
|                 KFC Regular Coleslaw|1 serve (110 g)|  93.0| 173.0|           1.1|          14.3|          3.5| 10.8|    0.3|      3.2|         |
|    Coles Sweet & Sour Chicken & Rice|         1 meal| 378.0| 595.0|          26.9|          60.1|          3.4| 12.7|    0.7|      2.2|      0.4|
|           KFC Regular Potato & Gravy|1 serve (110 g)|  64.0| 532.0|           1.9|          12.1|          0.9|  0.8|    0.1|      0.8|         |
|                  Sanitarium Weet-Bix|      1 biscuit|  55.0|  42.0|           2.1|          11.2|          0.2|  0.5|    0.1|      0.2|      0.0|
|                 KFC Saucy Tomato Dip| 3 serve (87 g)| 105.0| 765.0|           1.5|          24.1|          0.3| 21.1|    0.0|      0.3|         |
|                    KFC Texas BBQ Dip|4 serve (124 g)| 208.0|1252.0|           1.2|          48.2|          1.2| 40.8|    1.2|      0.0|         |
|       Solution[5] = 0.004673959132599439|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                    total|               |1959.0|5264.0|( 37.5%) 183.6|( 37.5%) 183.6|( 25.0%) 54.5| 61.5|   17.8|     35.4|      1.2|
|                                  gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|    Coles Hot Roast Chicken (No Stuffing)|          180 g| 289.8| 810.0|          44.0|           0.5|         12.4|  0.4|    3.6|      8.8|         |
|                   Barbell Biltong Chilli|           60 g| 235.2| 534.0|          26.6|           0.9|         13.9|  0.1|    5.6|      7.7|      0.5|
|            Swisse High Strength Fish Oil|     10 capsule| 158.0|  10.0|           3.0|           1.0|         15.8|  0.0|    4.0|     11.9|      0.0|
|                   ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|Coles Black Bean Chicken & Egg Fried Rice|         2 meal| 686.0|1540.0|          50.5|         105.0|          7.1| 12.1|    1.4|      5.0|      0.7|
|               KFC Regular Potato & Gravy|1 serve (110 g)|  64.0| 532.0|           1.9|          12.1|          0.9|  0.8|    0.1|      0.8|         |
|                            KFC Doom Dust| 3 serve (12 g)|  36.0|1044.0|           0.6|           7.7|          0.3|  4.0|    0.0|      0.3|         |
|                        KFC Texas BBQ Dip| 1 serve (31 g)|  52.0| 313.0|           0.3|          12.1|          0.3| 10.2|    0.3|      0.0|         |
|                      KFC Smoky Maple Dip| 3 serve (87 g)| 165.0| 381.0|           0.9|          38.4|          0.9| 32.1|    0.9|      0.0|         |
|   Solution[6] = 0.004493941740861762|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                total|               |1959.0|5903.0|( 37.5%) 183.6|( 37.5%) 183.5|( 25.0%) 54.5|102.7|   16.3|     38.0|      0.2|
|                              gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|Coles Hot Roast Chicken (No Stuffing)|          420 g| 676.2|1890.0|         102.7|           1.3|         28.9|  0.8|    8.4|     20.5|         |
|               Barbell Biltong Chilli|           20 g|  78.4| 178.0|           8.9|           0.3|          4.6|  0.0|    1.9|      2.6|      0.2|
|        Swisse High Strength Fish Oil|      8 capsule| 126.4|   8.0|           2.4|           0.8|         12.6|  0.0|    3.2|      9.5|      0.0|
|               ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|           KFC Regular Potato & Gravy|2 serve (220 g)| 128.0|1064.0|           3.8|          24.1|          1.8|  1.6|    0.2|      1.6|         |
|                  Sanitarium Weet-Bix|      3 biscuit| 165.0| 126.0|           6.2|          33.5|          0.7|  1.5|    0.2|      0.5|      0.0|
|                   KFC Korean BBQ Dip| 1 serve (29 g)|  45.0| 253.0|           0.6|           9.5|          0.5|  7.9|    0.3|      0.2|         |
|                 KFC Saucy Tomato Dip|5 serve (145 g)| 175.0|1275.0|           2.5|          40.2|          0.5| 35.2|    0.0|      0.5|         |
|                    KFC Texas BBQ Dip| 1 serve (31 g)|  52.0| 313.0|           0.3|          12.1|          0.3| 10.2|    0.3|      0.0|         |
|                 KFC Sweet & Sour Dip|4 serve (116 g)| 240.0| 696.0|           0.4|          56.0|          1.6| 43.5|    0.0|      1.6|         |
|   Solution[7] = 0.003310404696699242|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                total|               |1959.0|4408.0|( 37.5%) 183.6|( 37.5%) 183.6|( 25.0%) 54.5| 82.5|   16.6|     37.3|      0.6|
|                              gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|Coles Hot Roast Chicken (No Stuffing)|          300 g| 483.0|1350.0|          73.4|           0.9|         20.7|  0.6|    6.0|     14.7|         |
|               Barbell Biltong Chilli|           30 g| 117.6| 267.0|          13.3|           0.4|          6.9|  0.0|    2.8|      3.9|      0.3|
|        Swisse High Strength Fish Oil|      8 capsule| 126.4|   8.0|           2.4|           0.8|         12.6|  0.0|    3.2|      9.5|      0.0|
|               ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|                 KFC Regular Coleslaw|1 serve (110 g)|  93.0| 173.0|           1.1|          14.3|          3.5| 10.8|    0.3|      3.2|         |
|    Coles Sweet & Sour Chicken & Rice|         1 meal| 378.0| 595.0|          26.9|          60.1|          3.4| 12.7|    0.7|      2.2|      0.4|
|                      KFC Dinner Roll| 1 serve (39 g)| 107.0| 129.0|           4.1|          17.0|          2.5|  2.9|    0.3|      2.2|         |
|                  Sanitarium Weet-Bix|      2 biscuit| 110.0|  84.0|           4.2|          22.4|          0.4|  1.0|    0.1|      0.3|      0.0|
|                   KFC Korean BBQ Dip| 1 serve (29 g)|  45.0| 253.0|           0.6|           9.5|          0.5|  7.9|    0.3|      0.2|         |
|                 KFC Saucy Tomato Dip| 2 serve (58 g)|  70.0| 510.0|           1.0|          16.1|          0.2| 14.1|    0.0|      0.2|         |
|                    KFC Texas BBQ Dip| 3 serve (93 g)| 156.0| 939.0|           0.9|          36.2|          0.9| 30.6|    0.9|      0.0|         |
|  Solution[8] = 0.0026231883577797206|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                total|               |1959.0|5929.0|( 37.5%) 183.6|( 37.5%) 183.6|( 25.0%) 54.5| 79.4|   17.0|     37.2|      0.3|
|                              gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|Coles Hot Roast Chicken (No Stuffing)|          380 g| 611.8|1710.0|          92.9|           1.1|         26.2|  0.8|    7.6|     18.6|         |
|               Barbell Biltong Chilli|           30 g| 117.6| 267.0|          13.3|           0.4|          6.9|  0.0|    2.8|      3.9|      0.3|
|        Swisse High Strength Fish Oil|      7 capsule| 110.6|   7.0|           2.1|           0.7|         11.1|  0.0|    2.8|      8.3|      0.0|
|               ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|                      KFC Dinner Roll| 1 serve (39 g)| 107.0| 129.0|           4.1|          17.0|          2.5|  2.9|    0.3|      2.2|         |
|           KFC Regular Potato & Gravy|1 serve (110 g)|  64.0| 532.0|           1.9|          12.1|          0.9|  0.8|    0.1|      0.8|         |
|                  Sanitarium Weet-Bix|      5 biscuit| 275.0| 210.0|          10.4|          55.9|          1.1|  2.5|    0.3|      0.8|      0.0|
|                   KFC Korean BBQ Dip| 2 serve (58 g)|  90.0| 506.0|           1.2|          19.0|          1.0| 15.8|    0.6|      0.4|         |
|                        KFC Doom Dust| 5 serve (20 g)|  60.0|1740.0|           1.0|          12.8|          0.5|  6.7|    0.0|      0.5|         |
|                 KFC Sweet & Sour Dip| 2 serve (58 g)| 120.0| 348.0|           0.2|          28.0|          0.8| 21.7|    0.0|      0.8|         |
|           KFC Hot Honey Habanero Dip| 2 serve (66 g)| 130.0| 380.0|           0.6|          30.6|          0.6| 26.3|    0.6|      0.0|         |
|      Solution[9] = 0.0000846980826262904|         amount|  kcal|sodium|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|
|                                    total|               |1959.0|5097.0|( 37.5%) 183.6|( 37.5%) 183.6|( 25.0%) 54.5| 95.4|   16.1|     37.9|      0.5|
|                                  gelatin|           10 g|  35.0|   0.0|           8.8|           0.0|          0.0|     |       |         |         |
|    Coles Hot Roast Chicken (No Stuffing)|          300 g| 483.0|1350.0|          73.4|           0.9|         20.7|  0.6|    6.0|     14.7|         |
|                   Barbell Biltong Chilli|           20 g|  78.4| 178.0|           8.9|           0.3|          4.6|  0.0|    1.9|      2.6|      0.2|
|            Swisse High Strength Fish Oil|      7 capsule| 110.6|   7.0|           2.1|           0.7|         11.1|  0.0|    2.8|      8.3|      0.0|
|                   ON Gold Whey Chocolate|        2 scoop| 238.0| 100.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         |
|                    KFC 1 Original Tender| 1 serve (57 g)| 135.0| 598.0|          11.5|           6.2|          7.1|  0.1|    0.7|      6.4|         |
|Coles Black Bean Chicken & Egg Fried Rice|         1 meal| 343.0| 770.0|          25.2|          52.5|          3.5|  6.0|    0.7|      2.5|      0.4|
|                          KFC Dinner Roll| 1 serve (39 g)| 107.0| 129.0|           4.1|          17.0|          2.5|  2.9|    0.3|      2.2|         |
|                            KFC Doom Dust|  2 serve (8 g)|  24.0| 696.0|           0.4|           5.1|          0.2|  2.7|    0.0|      0.2|         |
|                     KFC Saucy Tomato Dip| 1 serve (29 g)|  35.0| 255.0|           0.5|           8.0|          0.1|  7.0|    0.0|      0.1|         |
|                      KFC Smoky Maple Dip| 2 serve (58 g)| 110.0| 254.0|           0.6|          25.6|          0.6| 21.4|    0.6|      0.0|         |
|               KFC Hot Honey Habanero Dip|4 serve (132 g)| 260.0| 760.0|           1.2|          61.2|          1.2| 52.7|    1.2|      0.0|         |
```