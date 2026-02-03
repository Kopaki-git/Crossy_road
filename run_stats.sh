#!/bin/bash

# Crée un fichier pour stocker les scores
output_file="ai_scores.txt"
> "$output_file"  # Vide le fichier s'il existe déjà

# Variables pour les statistiques
total=0
count=0
min=999999
max=0

echo "Running 50 tests..."

# Boucle principale
for i in {1..50}
do
    echo "Test $i/50..."
    
    # Lance le jeu et capture le dernier nombre affiché (le score)
    score=$(make run_sdl 2>/dev/null | tail -n 1)
    
    # Vérifie que le score est un nombre
    if [[ $score =~ ^[0-9]+$ ]]; then
        echo "$score" >> "$output_file"
        
        # Met à jour les statistiques
        total=$((total + score))
        count=$((count + 1))
        
        # Met à jour min et max
        if [ $score -lt $min ]; then
            min=$score
        fi
        if [ $score -gt $max ]; then
            max=$score
        fi
    fi
done

# Calcule la moyenne
if [ $count -gt 0 ]; then
    average=$(echo "scale=2; $total / $count" | bc)
else
    average=0
fi

# Calcule l'écart-type
if [ $count -gt 0 ]; then
    variance=$(awk '{sum+=$1*$1; sumsq+=$1}END{print sum/NR-(sumsq/NR)**2}' "$output_file")
    stddev=$(echo "scale=2; sqrt($variance)" | bc)
else
    stddev=0
fi

# Affiche les résultats
echo ""
echo "Statistics:"
echo "----------"
echo "Number of tests: $count"
echo "Average score: $average"
echo "Minimum score: $min"
echo "Maximum score: $max"
echo "Standard deviation: $stddev"
echo ""
echo "All scores have been saved to $output_file"
