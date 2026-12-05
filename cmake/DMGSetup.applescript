on run argv
    set volumeName to item 1 of argv
    set backgroundPath to "/Volumes/" & volumeName & "/.background/background.tiff"
    set backgroundImage to (POSIX file backgroundPath) as alias

    tell application "Finder"
        tell disk volumeName
            open

            set current view of container window to icon view

            set toolbar visible of container window to false
            set statusbar visible of container window to false
            set bounds of container window to {200, 120, 839, 552}

            tell icon view options of container window
                set icon size to 96
                set arrangement to not arranged
                set background picture to backgroundImage
            end tell

            set position of item "QBudget.app" of container window to {200, 200}
            set position of item "Applications" of container window to {440, 200}

            delay 0.5

            update without registering applications
            close
        end tell
    end tell
end run
