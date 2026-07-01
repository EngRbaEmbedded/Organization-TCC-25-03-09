# autorun.prg
#
# CDAutoRun version 1.0.2 written by Peter Harrison © 1999
# http://www.timeless.co.zw/
# With each command (specified within [ and ]) the lines following
# it are compulsory and the parameter order must not be changed.
# valid scripting commands:
#
# [splash]
# allup.bmp
# allhighlight.bmp
# alldown.bmp
# welcome.wav
# Title of Splash Screen
#
# [button]
# 20                     (start x position in window)
# 100                    (start y position in window)
# 200                    (end x position in window)
# 150                    (end y position in window)
# highlight.wav          (sound to play when highlighted)
# sound.wav              (sound to play when pressed)
# \myprog\setup.exe      (command to execute, use * for no action,
#                        assume that there are no paths setup, use
#                        explorer \ to browse this CD. The
#                        commercial version of CD AutoRun allows
#                        launching of URLs in the default web
#                        browser, e-mail peter@timeless.co.zw
#                        for more information about the comercial version)
# CloseAfterClick        (alternatively NoCloseAfterClick)

[splash]
Ecran Home 2.bmp
Ecran Home 1.bmp
Ecran Home 1.bmp
*
Open AT v3r02 Setup


[button]
160
60
280
90
lit.wav
click.wav
explorer ..\readme.html
NoCloseAfterClick

[button]
130
95
300
125
lit.wav
click.wav
..\setup\disk1\setup.exe
NoCloseAfterClick

[button]
100
145
390
170
lit.wav
click.wav
..\Software\Wavecom Tools\Development ToolKit\disk1\setup.exe
NoCloseAfterClick

[button]
90
185
330
215
lit.wav
click.wav
explorer ..\Documentation\readme.html
NoCloseAfterClick

[button]
80
230
260
260
lit.wav
click.wav
explorer ..\
NoCloseAfterClick

[button]
90
285
180
315
lit.wav
click.wav
*
CloseAfterClick

