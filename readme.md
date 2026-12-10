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

1. install x64 cpu, preferably with avx512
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
		kcal         "1700  : 1800"//[1700 , 1800] ∋ total_kcal = protein(g) * 4(kcal/g) + carbs(g) * 4(kcal/g) + fat(g) * 9(kcal/g)
		protein_ratio"0.345 : 0.45"//[0.345, 0.45] ∋ protein(g) * 4(kcal/g) / total_kcal
		carbs_ratio  "0.35  : 0.45"//[0.35 , 0.45] ∋ carbs  (g) * 4(kcal/g) / total_kcal
		fat_ratio    "0.20  : 0.29"//[0.20 , 0.29] ∋ fat    (g) * 9(kcal/g) / total_kcal
	}
	//do not put 0 kcal food here
	foods
	[
		//limit"min:max" means every result must contain [min, max] servings of this food, for example i want [6,12] fish oil in diet
		{ name"Fish Oil"                                  limit"6:12"serving"1 capsule" kcal:15.8 protein:0.3   carbs:0.1   fat:1.6  sugar:0 saturated_fat:0.4 trans_fat:0 sodium:1 }
		//limit"n"       means every result must contain exactly n  servings of this food, for example i want exactly 1 gelatin in diet
		{ name"gelatin"                                   limit"1"   serving"10 g"      kcal:35   protein:9 }
		{ name"ON Gold Whey Chocolate"                    limit"0:2" serving"1 scoop"   kcal:119  protein:24    carbs:3     fat:1.5    sugar:1 saturated_fat:1 sodium:50 }
		{ name"Sanitarium Weet-Bix"                       limit"0:7" serving"1 biscuit" kcal:53.5 protein:1.85  carbs:10.05 fat:0.2  sugar:0.5 saturated_fat:0.05 unsaturated_fat:0.15 trans_fat:0 sodium:40.5 }
		{ name"Morning Sun 97% Fat Free Fruit Muesli"     limit"0"   serving"10 g"      kcal:34.65583 protein:1.02  carbs:6.54 fat:0.19  sugar:1.11 saturated_fat:0.04 trans_fat:0 sodium:1.2 }
		//split:n        means every result can contain 1/n*integer servings of this food, for example, results can contain 110g of biltong. note that limit here still means 0:4 servings, so maximum is still 400g
		{ name"Biltong"                                           split:10 limit"0:4" serving"100 g"     kcal:392  protein:44.5  carbs:1.5   fat:23.2 sugar:0.1 saturated_fat:9.4 unsaturated_fat:12.9 trans_fat:0.9 sodium:890 }
		//for kfc/mcd you can ask llm to dump their nutrition pdf into config.sjn, note that each country can have different menus, so make sure you specify location in prompt
		{ name"Mcd Brekkie McWrap"                                         serving"1 serve (194 g)"  kcal:446  protein:18.4  carbs:36.8  fat:24.4 sugar:6.1 saturated_fat:7.7 sodium:1061 }
		{ name"Mcd Mega Brekkie McWrap"                                    serving"1 serve (318 g)"  kcal:786  protein:40.2  carbs:53.7  fat:45.2 sugar:7.6 saturated_fat:18.1 sodium:1734 }
		{ name"Mcd Spicy Chicken McWrap"                                   serving"1 serve (294 g)"  kcal:585  protein:29    carbs:51.6  fat:28.3 sugar:4.1 saturated_fat:6.3 sodium:1260 }
		{ name"Mcd Crispy Chicken Snack Wrap"                              serving"1 serve (128 g)"  kcal:316  protein:12.2  carbs:32.2  fat:14.3 sugar:1.7 saturated_fat:2.9 sodium:491 }
		{ name"Mcd Classic Chicken McWrap"                                 serving"1 serve (297 g)"  kcal:691  protein:23.1  carbs:62.1  fat:38.5 sugar:3.8 saturated_fat:5.8 sodium:1137 }
		{ name"Mcd Deluxe Brekkie McWrap"                                  serving"1 serve (264 g)"  kcal:505  protein:20.2  carbs:37.8  fat:29.4 sugar:6.5 saturated_fat:8.4 sodium:1115 }
		{ name"Mcd Hotcakes with Butter & Syrup"                           serving"1 serve (228 g)"  kcal:595  protein:9.1   carbs:97.1  fat:18.2 sugar:44.5 saturated_fat:7.8 sodium:578 }
		{ name"Mcd Hash Brown"                                             serving"1 serve (55.6 g)" kcal:144  protein:1.4   carbs:12.5  fat:9.6  sugar:0.2 saturated_fat:0.8 sodium:294 }
		{ name"Mcd Bacon & Egg McMuffin"                                   serving"1 serve (135 g)"  kcal:282  protein:17.6  carbs:25.3  fat:11.8 sugar:2.7 saturated_fat:5.2 sodium:608 }
		{ name"Mcd Mighty McMuffin"                                        serving"1 serve (207 g)"  kcal:441  protein:29.7  carbs:30.8  fat:21.7 sugar:7 saturated_fat:10 sodium:1111 }
		{ name"Mcd Double Sausage McMuffin"                                serving"1 serve (160 g)"  kcal:449  protein:26.5  carbs:25.9  fat:26.2 sugar:2.9 saturated_fat:13.3 sodium:747 }
		{ name"Mcd Sausage & Egg McMuffin"                                 serving"1 serve (158 g)"  kcal:367  protein:21.9  carbs:25.5  fat:19.3 sugar:2.7 saturated_fat:9.2 sodium:592 }
		{ name"Mcd Ham & Cheese Pocket"                                    serving"1 serve (82 g)"   kcal:209  protein:10.9  carbs:19.1  fat:9.1  sugar:1.9 saturated_fat:5.2 sodium:541 }
		{ name"Mcd Sausage McMuffin"                                       serving"1 serve (109 g)"  kcal:297  protein:15.9  carbs:25.2  fat:14   sugar:2.5 saturated_fat:7.5 sodium:540 }
		{ name"Mcd Double Bacon & Egg McMuffin"                            serving"1 serve (151 g)"  kcal:327  protein:21.5  carbs:25.4  fat:15.1 sugar:3 saturated_fat:6 sodium:899 }
		{ name"Mcd Double Sausage & Egg McMuffin"                          serving"1 serve (208 g)"  kcal:521  protein:32.3  carbs:26.3  fat:31.7 sugar:3.1 saturated_fat:14.9 sodium:797 }
		{ name"Mcd Chicken & Bacon McMuffin"                               serving"1 serve (181 g)"  kcal:428  protein:22.9  carbs:38.6  fat:19.6 sugar:3.1 saturated_fat:5.1 sodium:882 }
		{ name"Mcd Big Brekkie Burger"                                     serving"1 serve (305 g)"  kcal:751  protein:39.6  carbs:54    fat:40.9 sugar:11.5 saturated_fat:15.2 sodium:1504 }
		{ name"Mcd Chicken McMuffin"                                       serving"1 serve (165 g)"  kcal:401  protein:19.2  carbs:38.3  fat:18.4 sugar:2.9 saturated_fat:4.6 sodium:705 }
		{ name"Mcd Deluxe Bacon & Egg McMuffin"                            serving"1 serve (195 g)"  kcal:329  protein:18.1  carbs:26.8  fat:15.9 sugar:3.6 saturated_fat:5.6 sodium:727 }
		{ name"Mcd Deluxe Sausage & Egg McMuffin"                          serving"1 serve (218 g)"  kcal:410  protein:22.3  carbs:27.1  fat:22.8 sugar:3.6 saturated_fat:9.4 sodium:652 }
		{ name"Mcd Deluxe Mighty McMuffin"                                 serving"1 serve (260 g)"  kcal:486  protein:30.2  carbs:30.1  fat:26.4 sugar:6.3 saturated_fat:10.7 sodium:1223 }
		{ name"Mcd Birdie Bacon & Egg McMuffin"                            serving"1 serve (135 g)"  kcal:378  protein:18    carbs:27.7  fat:21.3 sugar:4.5 saturated_fat:6 sodium:781 }
		{ name"Mcd Birdie Brekkie McWrap"                                  serving"1 serve (177 g)"  kcal:519  protein:18.3  carbs:34.7  fat:33.5 sugar:4.1 saturated_fat:8.3 sodium:1010 }
		{ name"Mcd Birdie Sausage & Egg McMuffin"                          serving"1 serve (158 g)"  kcal:457  protein:22.2  carbs:28    fat:28.2 sugar:4.4 saturated_fat:9.7 sodium:704 }
		{ name"Mcd Cheeseburger"                                           serving"1 serve (119 g)"  kcal:319  protein:15.3  carbs:31    fat:14.3 sugar:7.4 saturated_fat:7.1 sodium:792 }
		{ name"Mcd Double Cheeseburger"                                    serving"1 serve (176 g)"  kcal:481  protein:26.2  carbs:34.4  fat:25.9 sugar:8.2 saturated_fat:13.7 sodium:1223 }
		{ name"Mcd Hamburger"                                              serving"1 serve (118 g)"  kcal:294  protein:14.2  carbs:30.2  fat:12.3 sugar:6.8 saturated_fat:5.4 sodium:678 }
		{ name"Mcd Big Mac"                                                serving"1 serve (244 g)"  kcal:621  protein:28.7  carbs:46.5  fat:34.4 sugar:8 saturated_fat:13.8 sodium:1119 }
		{ name"Mcd McChicken"                                              serving"1 serve (195 g)"  kcal:431  protein:16.2  carbs:45.2  fat:19.7 sugar:7.6 saturated_fat:2.5 sodium:652 }
		{ name"Mcd Chicken 'n' Cheese"                                     serving"1 serve (161 g)"  kcal:418  protein:16.7  carbs:39.3  fat:21   sugar:5.3 saturated_fat:3.7 sodium:701 }
		{ name"Mcd Filet-O-Fish"                                           serving"1 serve (140 g)"  kcal:337  protein:14.6  carbs:34.6  fat:14.5 sugar:5.2 saturated_fat:2.5 sodium:618 }
		{ name"Mcd Triple Cheeseburger"                                    serving"1 serve (241 g)"  kcal:687  protein:40.5  carbs:37.8  fat:41   sugar:8.9 saturated_fat:22.1 sodium:1413 }
		{ name"Mcd Double Filet-O-Fish"                                    serving"1 serve (211 g)"  kcal:486  protein:25.3  carbs:42.9  fat:22.2 sugar:5.8 saturated_fat:4.2 sodium:876 }
		{ name"Mcd McSpicy"                                                serving"1 serve (245 g)"  kcal:555  protein:28.1  carbs:47.3  fat:26.6 sugar:7.2 saturated_fat:3.7 sodium:1162 }
		{ name"Mcd Quarter Pounder"                                        serving"1 serve (211 g)"  kcal:545  protein:31.1  carbs:37    fat:29.2 sugar:11.7 saturated_fat:14.6 sodium:1263 }
		{ name"Mcd Double Quarter Pounder"                                 serving"1 serve (313 g)"  kcal:844  protein:54.2  carbs:37.9  fat:51.6 sugar:12.3 saturated_fat:26 sodium:1827 }
		{ name"Mcd McCrispy Deluxe"                                        serving"1 serve (278 g)"  kcal:689  protein:27.7  carbs:56.1  fat:39   sugar:6.6 saturated_fat:6 sodium:1149 }
		{ name"Mcd McCrispy"                                               serving"1 serve (242 g)"  kcal:636  protein:24.5  carbs:55    fat:35.1 sugar:5.8 saturated_fat:3.3 sodium:991 }
		{ name"Mcd Big Arch"                                               serving"1 serve (404 g)"  kcal:1101 protein:58.8  carbs:57.5  fat:69.2 sugar:14.8 saturated_fat:28.8 sodium:2121 }
		{ name"Mcd Double Big Mac"                                         serving"1 serve (310 g)"  kcal:813  protein:42.4  carbs:51.6  fat:47.7 sugar:8.4 saturated_fat:20.4 sodium:1692 }
		{ name"Mcd Double McChicken"                                       serving"1 serve (283 g)"  kcal:621  protein:27.5  carbs:58.8  fat:29.5 sugar:7.8 saturated_fat:3.9 sodium:937 }
		{ name"Mcd Double Quarter Pounder BBQ Bacon & Crispy Onions"       serving"1 serve (329 g)"  kcal:922  protein:58.3  carbs:42.1  fat:56.5 sugar:13.7 saturated_fat:27.5 sodium:2052 }
		{ name"Mcd Quarter Pounder BBQ Bacon & Crispy Onions"              serving"1 serve (227 g)"  kcal:623  protein:35.1  carbs:41.3  fat:34.1 sugar:13 saturated_fat:16.1 sodium:1488 }
		{ name"Mcd Double Quarter Pounder Deluxe"                          serving"1 serve (379 g)"  kcal:888  protein:54.8  carbs:39.3  fat:55   sugar:13.2 saturated_fat:26.2 sodium:1962 }
		{ name"Mcd Quarter Pounder Deluxe"                                 serving"1 serve (277 g)"  kcal:589  protein:31.7  carbs:38.5  fat:32.6 sugar:12.6 saturated_fat:14.8 sodium:1398 }
		{ name"Mcd Cheesy McCrispy"                                        serving"1 serve (379 g)"  kcal:943  protein:42.4  carbs:84.9  fat:46.7 sugar:18.9 saturated_fat:14.9 sodium:2069 }
		{ name"Mcd Cheesy Quarter Pounder"                                 serving"1 serve (338 g)"  kcal:887  protein:45.7  carbs:57.7  fat:51   sugar:19 saturated_fat:22.3 sodium:1896 }
		{ name"Mcd Cheesy Double Quarter Pounder"                          serving"1 serve (440 g)"  kcal:1186 protein:68.9  carbs:58.5  fat:73.4 sugar:19.7 saturated_fat:33.7 sodium:2460 }
		{ name"Mcd McRib"                                                  serving"1 serve (192 g)"  kcal:452  protein:19.6  carbs:39.2  fat:23.4 sugar:10.1 saturated_fat:8.1 sodium:800 }
		{ name"Mcd McRib Deluxe"                                           serving"1 serve (249 g)"  kcal:542  protein:22.7  carbs:41.4  fat:30.8 sugar:11.4 saturated_fat:11 sodium:1024 }
		{ name"Mcd McSpicy Deluxe"                                         serving"1 serve (279 g)"  kcal:609  protein:31.2  carbs:48.3  fat:30.8 sugar:8 saturated_fat:6.5 sodium:1322 }
		{ name"Mcd 3pc Chicken McWings"                                    serving"1 serve (210 g)"  kcal:479  protein:27.5  carbs:20.6  fat:30.2 sugar:0.2 saturated_fat:5 sodium:1302 }
		{ name"Mcd 3pc Chicken McNuggets"                                  serving"1 serve (49 g)"   kcal:114  protein:6.5   carbs:7     fat:6.7  sugar:0.1 saturated_fat:0.8 sodium:195 }
		{ name"Mcd 6pc Chicken McNuggets"                                  serving"1 serve (97 g)"   kcal:229  protein:12.9  carbs:14    fat:13.4 sugar:0.3 saturated_fat:1.7 sodium:391 }
		{ name"Mcd 10pc Chicken McNuggets"                                 serving"1 serve (162 g)"  kcal:381  protein:21.5  carbs:23.3  fat:22.4 sugar:0.5 saturated_fat:2.8 sodium:651 }
		{ name"Mcd 20pc Chicken McNuggets"                                 serving"1 serve (324 g)"  kcal:762  protein:43.1  carbs:46.7  fat:44.7 sugar:1 saturated_fat:5.5 sodium:1302 }
		{ name"Mcd 40pc Chicken McNuggets"                                 serving"1 serve (648 g)"  kcal:1524 protein:86.2  carbs:93.3  fat:89.4 sugar:1.9 saturated_fat:11 sodium:2605 }
		{ name"Mcd Oreo Cookies McFlurry"                                  serving"1 serve (172 g)"  kcal:312  protein:7.3   carbs:47.2  fat:10.1 sugar:38.2 saturated_fat:6.2 sodium:168 }
		{ name"Mcd M&M's Minis McFlurry"                                   serving"1 serve (188 g)"  kcal:391  protein:8.4   carbs:57.5  fat:13.6 sugar:53.5 saturated_fat:8.9 sodium:98 }
		{ name"Mcd Small Caramel Sundae"                                   serving"1 serve (174 g)"  kcal:322  protein:6.6   carbs:56.1  fat:7.4  sugar:48.8 saturated_fat:5.2 sodium:142 }
		{ name"Mcd Soft Serve Cone"                                        serving"1 serve (89 g)"   kcal:139  protein:4     carbs:22    fat:3.7  sugar:17.3 saturated_fat:2.5 sodium:50 }
		{ name"Mcd McDonaldland Cookies"                                   serving"1 serve (60 g)"   kcal:271  protein:3.1   carbs:45    fat:8.2  sugar:16.4 saturated_fat:4 sodium:152 }
		{ name"Mcd Soft Serve Cone with CADBURY FLAKE"                     serving"1 serve (98 g)"   kcal:183  protein:4.6   carbs:27    fat:6.1  sugar:22.2 saturated_fat:4 sodium:58 }
		{ name"Mcd Biscoff McPops"                                         serving"1 serve (25 g)"   kcal:124  protein:1.3   carbs:12.5  fat:7.5  sugar:5.5 saturated_fat:2.8 sodium:198 }
		{ name"Mcd Choc McPops"                                            serving"1 serve (25 g)"   kcal:127  protein:1.6   carbs:11.5  fat:8.3  sugar:6 saturated_fat:3 sodium:66 }
		{ name"Mcd Berry McPops"                                           serving"1 serve (25 g)"   kcal:104  protein:1.4   carbs:11.3  fat:6    sugar:5.3 saturated_fat:2.8 sodium:65 }
		{ name"Mcd Regular Hot Fudge Sundae"                               serving"1 serve (173 g)"  kcal:316  protein:7.3   carbs:49.3  fat:9.6  sugar:45.3 saturated_fat:7.3 sodium:163 }
		{ name"Mcd Small Strawberry Sundae"                                serving"1 serve (172 g)"  kcal:266  protein:5.8   carbs:47.2  fat:5.5  sugar:44.6 saturated_fat:3.8 sodium:82 }
		{ name"Mcd Hot Apple Pie"                                          serving"1 serve (87 g)"   kcal:251  protein:1.9   carbs:28.8  fat:14   sugar:10.2 saturated_fat:3.2 sodium:136 }
		{ name"Mcd Small Plain Sundae"                                     serving"1 serve (135 g)"  kcal:194  protein:5.7   carbs:30    fat:5.5  sugar:27.4 saturated_fat:3.8 sodium:62 }
		{ name"Mcd The Everything Sundae McFlurry"                         serving"1 serve (233 g)"  kcal:579  protein:10.5  carbs:86    fat:20.7 sugar:74.7 saturated_fat:13.5 sodium:275 }
		{ name"Mcd Affogato"                                               serving"1 serve (196 g)"  kcal:252  protein:7.4   carbs:38.9  fat:7.2  sugar:35.5 saturated_fat:4.9 sodium:81 }
		{ name"Mcd Hazelnut Affogato"                                      serving"1 serve (216 g)"  kcal:298  protein:7.4   carbs:49.9  fat:7.2  sugar:46.5 saturated_fat:4.9 sodium:81 }
		{ name"Mcd Raisin Toast with Butter"                               serving"1 serve (82 g)"   kcal:239  protein:6.9   carbs:34.6  fat:7.1  sugar:11.3 saturated_fat:4.6 sodium:173 }
		{ name"Mcd Cheesy Toastie"                                         serving"1 serve (118.4 g)" kcal:315  protein:13.9  carbs:43.6  fat:9.2  sugar:3.1 saturated_fat:5.8 sodium:794 }
		{ name"Mcd Ham & Cheese Toastie"                                   serving"1 serve (157.4 g)" kcal:357  protein:19.8  carbs:43.6  fat:11.1 sugar:3.8 saturated_fat:6.5 sodium:1150 }
		{ name"Mcd Banana Bread with Butter"                               serving"1 serve (157 g)"  kcal:546  protein:7     carbs:70.3  fat:25.4 sugar:39.2 saturated_fat:8 sodium:319 }
		{ name"Mcd Apple Crumble Muffin"                                   serving"1 serve (171 g)"  kcal:595  protein:7     carbs:82.9  fat:25.7 sugar:38.6 saturated_fat:14.9 sodium:653 }
		{ name"Mcd Double Chocolate Muffin"                                serving"1 serve (161 g)"  kcal:678  protein:6.8   carbs:93.7  fat:29.9 sugar:48.3 saturated_fat:8.9 sodium:370 }
		{ name"Mcd Cheese & Tomato Toastie"                                serving"1 serve (162.4 g)" kcal:322  protein:14.3  carbs:44.5  fat:9.2  sugar:4 saturated_fat:5.8 sodium:797 }
		{ name"Mcd Ham, Cheese & Tomato Toastie"                           serving"1 serve (201.4 g)" kcal:362  protein:20.2  carbs:44.4  fat:11.1 sugar:4.5 saturated_fat:6.5 sodium:1153 }
		{ name"Mcd Small Fries"                                            serving"1 serve (72 g)"   kcal:219  protein:3.5   carbs:24.3  fat:11.5 sugar:0 saturated_fat:0.9 sodium:210 }
		{ name"Mcd Medium Little Nero's Pizza McShaker Fries"              serving"1 serve (107 g)"  kcal:326  protein:5.4   carbs:37.1  fat:16.7 sugar:1.8 saturated_fat:1.5 sodium:555 }
		{ name"KFC Garlic Parmesan Sub"                                    serving"1 serve (249 g)"  kcal:621  protein:32.9  carbs:51.9  fat:31   sugar:4.2 saturated_fat:5.4 sodium:1760 }
		{ name"KFC Hot Honey Habanero Sub"                                 serving"1 serve (257 g)"  kcal:581  protein:32.8  carbs:65.1  fat:20.8 sugar:16.5 saturated_fat:4.9 sodium:1820 }
		{ name"KFC Supercharged Sub"                                       serving"1 serve (245 g)"  kcal:597  protein:32.7  carbs:52.2  fat:28.2 sugar:4.8 saturated_fat:5.2 sodium:1779 }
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
		{ name"KFC 6 Nuggets"                                              serving"1 serve (125 g)"  kcal:311  protein:16.2  carbs:25.9  fat:15.7 sugar:11.1 saturated_fat:2.3 sodium:765 }
		{ name"KFC 10 Nuggets"                                             serving"1 serve (218 g)"  kcal:539  protein:27    carbs:47.8  fat:26.3 sugar:22.2 saturated_fat:3.9 sodium:1333 }
		{ name"KFC Regular Chips"                                          serving"1 serve (120 g)"  kcal:283  protein:4.4   carbs:40.6  fat:11.5 sugar:0.5 saturated_fat:1.1 sodium:113 }
		{ name"KFC Original Pepper Mayo Slider"                            serving"1 serve (115 g)"  kcal:305  protein:14.9  carbs:25.7  fat:15.6 sugar:2.6 saturated_fat:1.9 sodium:782 }
		{ name"KFC Original BBQ Slider"                                    serving"1 serve (116 g)"  kcal:278  protein:14.9  carbs:29.4  fat:10.8 sugar:6 saturated_fat:1.6 sodium:807 }
		{ name"KFC Original Supercharged Slider"                           serving"1 serve (116 g)"  kcal:294  protein:14.9  carbs:26.4  fat:14.1 sugar:3 saturated_fat:1.8 sodium:801 }
		{ name"KFC 3 Nuggets"                                              serving"1 serve (48 g)"   kcal:125  protein:8     carbs:6     fat:7.7  sugar:0.1 saturated_fat:1.2 sodium:296 }
		{ name"KFC Double Chocolate Mousse"                                serving"1 serve (92 g)"   kcal:356  protein:2.8   carbs:19.8  fat:29.9 sugar:16.8 saturated_fat:21.4 sodium:22 }
		{ name"KFC Zinger Protein Bowl"                                    serving"1 serve (359 g)"  kcal:552  protein:44    carbs:27.6  fat:28.9 sugar:9.8 saturated_fat:2.8 sodium:1531 }
		{ name"KFC Zinger Crunch Twister"                                  serving"1 serve (270 g)"  kcal:582  protein:27.4  carbs:53.4  fat:27.9 sugar:7 saturated_fat:4.8 sodium:1159 }
		{ name"KFC Original Crunch Twister"                                serving"1 serve (275 g)"  kcal:589  protein:29    carbs:48.9  fat:30   sugar:5.7 saturated_fat:4.8 sodium:1604 }
		{ name"KFC Zinger Crunch Bowl"                                     serving"1 serve (278 g)"  kcal:415  protein:23.2  carbs:27.5  fat:23.2 sugar:10 saturated_fat:2.2 sodium:988 }
		{ name"KFC Original Tenders Crunch Bowl"                           serving"1 serve (293 g)"  kcal:475  protein:25.5  carbs:29.3  fat:27.8 sugar:8.8 saturated_fat:2.5 sodium:1470 }
		{ name"KFC Large Chips"                                            serving"1 serve (240 g)"  kcal:567  protein:8.9   carbs:81.1  fat:23   sugar:7.1 saturated_fat:2.2 sodium:1155 }
		{ name"KFC Crunchy Jalapeno Slaw"                                  serving"1 serve (181 g)"  kcal:192  protein:2.8   carbs:18.4  fat:11.2 sugar:9.6 saturated_fat:0.9 sodium:309 }
		{ name"KFC Regular Potato & Gravy"                                 serving"1 serve (110 g)"  kcal:64   protein:1.9   carbs:12    fat:0.9  sugar:0.8 saturated_fat:0.1 sodium:532 }
		{ name"KFC Large Coleslaw"                                         serving"1 serve (450 g)"  kcal:380  protein:4.5   carbs:58.1  fat:14   sugar:43.2 saturated_fat:1.4 sodium:706 }
		{ name"KFC Regular Coleslaw"                                       serving"1 serve (110 g)"  kcal:93   protein:1.1   carbs:14.1  fat:3.4  sugar:10.6 saturated_fat:0.3 sodium:173 }
		{ name"KFC Dinner Roll"                                            serving"1 serve (39 g)"   kcal:107  protein:4     carbs:16.5  fat:2.4  sugar:2.8 saturated_fat:0.3 sodium:129 }
	]
	ratios
	[
		//i cant swallow Sanitarium Weet-Bix without whey chocolate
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
Found 8 solutions in 3.394962840714051ms                                                                                                                                                   
|Solution[0] = 30341.466522673927|           amount|  kcal|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|sodium|                                           
|                           total|                 |1702.7|( 35.0%) 149.1|( 36.0%) 153.4|( 28.9%) 54.7| 12.0|   22.7|     30.9|      1.1|3674.5|                                           
|                         gelatin|             10 g|  35.0|           8.8|           0.0|          0.0|     |       |         |         |      |                                           
|          ON Gold Whey Chocolate|          2 scoop| 238.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         | 100.0|                                           
|   Swisse High Strength Fish Oil|        6 capsule|  94.8|           1.8|           0.6|          9.5|  0.0|    2.4|      7.1|      0.0|   6.0|                                           
|             Sanitarium Weet-Bix|        7 biscuit| 374.5|          14.0|          76.2|          1.5|  3.8|    0.4|      1.1|      0.0| 283.5|                                           
|          Barbell Biltong Chilli|            120 g| 470.4|          53.3|           1.8|         27.8|  0.1|   11.3|     15.4|      1.1|1068.0|                                           
|Mcd Ham, Cheese & Tomato Toastie|1 serve (201.4 g)| 362.0|          20.4|          44.9|         11.2|  4.5|    6.6|      4.6|         |1153.0|                                           
|      KFC Regular Potato & Gravy|  2 serve (110 g)| 128.0|           3.8|          24.1|          1.8|  1.6|    0.2|      1.6|         |1064.0|                                           
|Solution[1] = 27949.633363344987|         amount|  kcal|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|sodium|                                             
|                           total|               |1707.6|( 34.6%) 147.6|( 36.6%) 156.2|( 28.8%) 54.7| 14.3|   18.8|     34.6|      1.3|3981.0|                                             
|                         gelatin|           10 g|  35.0|           8.8|           0.0|          0.0|     |       |         |         |      |                                             
|          ON Gold Whey Chocolate|        2 scoop| 238.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         | 100.0|                                             
|   Swisse High Strength Fish Oil|      6 capsule|  94.8|           1.8|           0.6|          9.5|  0.0|    2.4|      7.1|      0.0|   6.0|                                             
|             Sanitarium Weet-Bix|      6 biscuit| 321.0|          12.0|          65.3|          1.3|  3.2|    0.3|      1.0|      0.0| 243.0|                                             
|          Barbell Biltong Chilli|          140 g| 548.8|          62.2|           2.1|         32.4|  0.1|   13.1|     18.0|      1.3|1246.0|                                             
|                 KFC Dinner Roll| 2 serve (39 g)| 214.0|           8.3|          34.1|          5.0|  5.8|    0.6|      4.3|         | 258.0|                                             
|      KFC Regular Potato & Gravy|4 serve (110 g)| 256.0|           7.6|          48.2|          3.6|  3.2|    0.4|      3.2|         |2128.0|                                             
|Solution[2] = 26982.132052354347|         amount|  kcal|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|sodium|                                             
|                           total|               |1710.7|( 34.6%) 148.1|( 36.5%) 156.0|( 28.9%) 55.0| 12.1|   17.4|     36.5|      1.1|4312.5|                                             
|                         gelatin|           10 g|  35.0|           8.8|           0.0|          0.0|     |       |         |         |      |                                             
|          ON Gold Whey Chocolate|        2 scoop| 238.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         | 100.0|                                             
|   Swisse High Strength Fish Oil|      6 capsule|  94.8|           1.8|           0.6|          9.5|  0.0|    2.4|      7.1|      0.0|   6.0|                                             
|             Sanitarium Weet-Bix|      7 biscuit| 374.5|          14.0|          76.2|          1.5|  3.8|    0.4|      1.1|      0.0| 283.5|                                             
|          Barbell Biltong Chilli|          120 g| 470.4|          53.3|           1.8|         27.8|  0.1|   11.3|     15.4|      1.1|1068.0|                                             
|           KFC 1 Original Tender| 1 serve (57 g)| 135.0|          11.5|           6.2|          7.1|  0.1|    0.7|      6.4|         | 598.0|                                             
|                 KFC Dinner Roll| 1 serve (39 g)| 107.0|           4.1|          17.0|          2.5|  2.9|    0.3|      2.2|         | 129.0|                                             
|      KFC Regular Potato & Gravy|4 serve (110 g)| 256.0|           7.6|          48.2|          3.6|  3.2|    0.4|      3.2|         |2128.0|                                             
|Solution[3] = 22940.795336534415|         amount|  kcal|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|sodium|                                             
|                           total|               |1714.3|( 34.9%) 149.6|( 36.7%) 157.2|( 28.4%) 54.1| 10.7|   19.4|     33.4|      1.3|4916.5|                                             
|                         gelatin|           10 g|  35.0|           8.8|           0.0|          0.0|     |       |         |         |      |                                             
|          ON Gold Whey Chocolate|        2 scoop| 238.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         | 100.0|                                             
|   Swisse High Strength Fish Oil|      6 capsule|  94.8|           1.8|           0.6|          9.5|  0.0|    2.4|      7.1|      0.0|   6.0|                                             
|             Sanitarium Weet-Bix|      7 biscuit| 374.5|          14.0|          76.2|          1.5|  3.8|    0.4|      1.1|      0.0| 283.5|                                             
|          Barbell Biltong Chilli|          150 g| 588.0|          66.6|           2.2|         34.7|  0.1|   14.1|     19.3|      1.3|1335.0|                                             
|      KFC Regular Potato & Gravy|6 serve (110 g)| 384.0|          11.5|          72.3|          5.4|  4.8|    0.6|      4.8|         |3192.0|                                             
|Solution[4] = 20995.38950799224|         amount|  kcal|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|sodium|                                              
|                          total|               |1730.1|( 34.7%) 149.9|( 36.4%) 157.3|( 29.0%) 55.7| 10.7|   19.8|     34.5|      1.3|4917.5|                                              
|                        gelatin|           10 g|  35.0|           8.8|           0.0|          0.0|     |       |         |         |      |                                              
|         ON Gold Whey Chocolate|        2 scoop| 238.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         | 100.0|                                              
|  Swisse High Strength Fish Oil|      7 capsule| 110.6|           2.1|           0.7|         11.1|  0.0|    2.8|      8.3|      0.0|   7.0|                                              
|            Sanitarium Weet-Bix|      7 biscuit| 374.5|          14.0|          76.2|          1.5|  3.8|    0.4|      1.1|      0.0| 283.5|                                              
|         Barbell Biltong Chilli|          150 g| 588.0|          66.6|           2.2|         34.7|  0.1|   14.1|     19.3|      1.3|1335.0|                                              
|     KFC Regular Potato & Gravy|6 serve (110 g)| 384.0|          11.5|          72.3|          5.4|  4.8|    0.6|      4.8|         |3192.0|                                              
|Solution[5] = 20569.223746987685|         amount|  kcal|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|sodium|                                             
|                           total|               |1724.8|( 34.7%) 149.5|( 36.7%) 158.4|( 28.6%) 54.8| 11.0|   19.4|     34.0|      1.3|5408.0|                                             
|                         gelatin|           10 g|  35.0|           8.8|           0.0|          0.0|     |       |         |         |      |                                             
|          ON Gold Whey Chocolate|        2 scoop| 238.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         | 100.0|                                             
|   Swisse High Strength Fish Oil|      6 capsule|  94.8|           1.8|           0.6|          9.5|  0.0|    2.4|      7.1|      0.0|   6.0|                                             
|             Sanitarium Weet-Bix|      6 biscuit| 321.0|          12.0|          65.3|          1.3|  3.2|    0.3|      1.0|      0.0| 243.0|                                             
|          Barbell Biltong Chilli|          150 g| 588.0|          66.6|           2.2|         34.7|  0.1|   14.1|     19.3|      1.3|1335.0|                                             
|      KFC Regular Potato & Gravy|7 serve (110 g)| 448.0|          13.4|          84.4|          6.3|  5.6|    0.7|      5.6|         |3724.0|                                             
|Solution[6] = 17526.603922387105|         amount|  kcal|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|sodium|                                             
|                           total|               |1753.5|( 35.1%) 154.1|( 35.9%) 157.4|( 29.0%) 56.4| 10.7|   20.3|     34.6|      1.4|5005.5|                                             
|                         gelatin|           10 g|  35.0|           8.8|           0.0|          0.0|     |       |         |         |      |                                             
|          ON Gold Whey Chocolate|        2 scoop| 238.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         | 100.0|                                             
|   Swisse High Strength Fish Oil|      6 capsule|  94.8|           1.8|           0.6|          9.5|  0.0|    2.4|      7.1|      0.0|   6.0|                                             
|             Sanitarium Weet-Bix|      7 biscuit| 374.5|          14.0|          76.2|          1.5|  3.8|    0.4|      1.1|      0.0| 283.5|                                             
|          Barbell Biltong Chilli|          160 g| 627.2|          71.1|           2.4|         37.0|  0.2|   15.0|     20.6|      1.4|1424.0|                                             
|      KFC Regular Potato & Gravy|6 serve (110 g)| 384.0|          11.5|          72.3|          5.4|  4.8|    0.6|      4.8|         |3192.0|                                             
|Solution[7] = 15819.760152075582|         amount|  kcal|       protein|         carbs|          fat|sugar|fat sat|fat unsat|fat trans|sodium|                                             
|                           total|               |1757.3|( 34.6%) 151.9|( 36.9%) 162.2|( 28.5%) 55.7| 12.8|   19.6|     34.7|      1.3|4513.5|                                             
|                         gelatin|           10 g|  35.0|           8.8|           0.0|          0.0|     |       |         |         |      |                                             
|          ON Gold Whey Chocolate|        2 scoop| 238.0|          47.0|           5.9|          2.9|  2.0|    2.0|      1.0|         | 100.0|                                             
|   Swisse High Strength Fish Oil|      6 capsule|  94.8|           1.8|           0.6|          9.5|  0.0|    2.4|      7.1|      0.0|   6.0|                                             
|             Sanitarium Weet-Bix|      7 biscuit| 374.5|          14.0|          76.2|          1.5|  3.8|    0.4|      1.1|      0.0| 283.5|                                             
|          Barbell Biltong Chilli|          150 g| 588.0|          66.6|           2.2|         34.7|  0.1|   14.1|     19.3|      1.3|1335.0|                                             
|                 KFC Dinner Roll| 1 serve (39 g)| 107.0|           4.1|          17.0|          2.5|  2.9|    0.3|      2.2|         | 129.0|                                             
|      KFC Regular Potato & Gravy|5 serve (110 g)| 320.0|           9.5|          60.3|          4.5|  4.0|    0.5|      4.0|         |2660.0|
```