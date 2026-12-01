const std = @import("std");

const allocator = std.heap.page_allocator;

fn part1(input: [][]const u8) usize {
    var length: usize = 0;
    for (input) |line| {
        length += line.len;
    }
    return length;
}

pub fn main(init: std.process.Init) !void {
    const io = init.io;

    var buffer: [4096]u8 = undefined;
    var stdin_reader = std.Io.File.stdin().reader(io, &buffer);
    const stdin = &stdin_reader.interface;

    var stdout_writer = std.Io.File.stdout().writer(io, &.{});
    const stdout = &stdout_writer.interface;

    var input: std.ArrayList([]const u8) = .empty;
    defer input.deinit(allocator);
    while (stdin.takeDelimiter('\n') catch null) |line| {
        const copy = try allocator.dupe(u8, line);
        try input.append(allocator, copy);
    }
    defer {
        for (input.items) |line| allocator.free(line);
    }

    try stdout.print("{}\n", .{ part1(input.items) });
}
