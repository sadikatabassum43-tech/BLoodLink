#!/bin/bash

echo "=================================="
echo "          BLOODLINK"
echo "   Blood Bank Management System"
echo "=================================="

echo "1. Start BloodLink"
echo "2. Exit"

echo "=================================="

read -p "Enter your choice: " choice

case $choice in

    1)
        echo "Starting BloodLink..."
        ./bloodlink
        ;;

    2)
        echo "Thank you for using BloodLink!"
        exit
        ;;

    *)
        echo "Invalid choice! Please try again."
        ;;

esac

