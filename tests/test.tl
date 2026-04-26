import std.fs;

process.stdout.write("Enter your name: ");

extern buffer = Buffer.alloc(1024);

extern bytesRead = fs.readSync(0, buffer, 0, 1024);

extern name = buffer.toString('utf8', 0, bytesRead).trim();

outln("Hello, " + name + "!");