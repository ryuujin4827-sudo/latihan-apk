import sys
src = sys.argv[1]
p = src + "/platform/native_renderer.c"
t = open(p, encoding="utf-8", errors="replace").read()

def rep(old, new, label):
    global t
    print("[patch]", label, ":", t.count(old), "kali")
    t = t.replace(old, new)

rep("GLenum err = gladLoadGL();",
    "GLenum err = gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);",
    "glad loader")
rep("int minor_version = 3;", "int minor_version = 0;", "versi ES 3.0")
rep("int profile = SDL_GL_CONTEXT_PROFILE_CORE;",
    "int profile = SDL_GL_CONTEXT_PROFILE_ES;", "profil ES")
rep("#version 140",
    "#version 300 es\\nprecision highp float;\\nprecision highp int;\\nprecision highp sampler2D;",
    "versi shader")
rep("glPolygonMode(GL_FRONT_AND_BACK, enable ? GL_LINE : GL_FILL);",
    "(void)enable;", "polygon mode")
rep("glPushDebugGroup(GL_DEBUG_SOURCE_APPLICATION, 0x8000, strlen(label), label);",
    "(void)label;", "push debug")
rep("glPopDebugGroup();", "(void)0;", "pop debug")

open(p, "w", encoding="utf-8").write(t)

import os
m = os.path.normpath(os.path.join(src, "..", "..", "src", "main", "AndroidManifest.xml"))
x = open(m, encoding="utf-8").read()
if "MANAGE_EXTERNAL_STORAGE" not in x:
    x = x.replace("<application", '<uses-permission android:name="android.permission.MANAGE_EXTERNAL_STORAGE"/>\n    <application', 1)
open(m, "w", encoding="utf-8").write(x)
print("[patch] izin semua file:", "MANAGE_EXTERNAL_STORAGE" in x)
