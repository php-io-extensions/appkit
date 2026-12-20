<?php

declare(strict_types=1);

it('installs the headers an extension built on appkit includes', function () {
    // install-macos.sh and make install put appkit.so in extension_dir and the headers beside PHP's own. A module loaded
    // from anywhere else (a Homebrew formula's keg, a build folder) came with no headers to look for.
    if (! is_file(ini_get('extension_dir').'/appkit.so')) {
        test()->markTestSkipped('appkit.so is not in this PHP\'s extension_dir: it was not installed by install-macos.sh or make install');
    }

    $include = trim((string) shell_exec(escapeshellarg(dirname(PHP_BINARY).'/php-config').' --include-dir'));

    foreach (['php_appkit.h', 'php_appkit_api.h', 'src/runtime.h', 'src/controls.h'] as $header) {
        expect(is_file("$include/ext/appkit/$header"))->toBeTrue("$include/ext/appkit/$header");
    }
});
