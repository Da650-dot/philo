#!/bin/bash

# Cores para output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Função para mostrar header
print_header() {
    echo -e "${BLUE}"
    echo "╔════════════════════════════════════════════╗"
    echo "║    PHILOSOPHERS BONUS - TEST SUITE        ║"  
    echo "║     (Processos e Semáforos)               ║"
    echo "╚════════════════════════════════════════════╝"
    echo -e "${NC}"
}

# Função para testar um caso
test_case() {
    local test_num=$1
    local test_desc=$2
    local args=$3
    local should_die=$4
    local timeout_val=$5
    
    echo -n "[$test_num/10] Test: $test_desc "
    
    # Executa o teste com timeout
    if [ "$should_die" = "1" ]; then
        # Teste onde alguém deve morrer
        timeout $timeout_val ./philo_bonus $args > /tmp/philo_bonus_output 2>&1
        if grep -q "died" /tmp/philo_bonus_output; then
            echo -e "${GREEN}✅ PASSED - Death detected${NC}"
            return 0
        else
            echo -e "${RED}❌ FAILED - No death detected${NC}"
            cat /tmp/philo_bonus_output | tail -5
            return 1
        fi
    else
        # Teste onde ninguém deve morrer
        timeout $timeout_val ./philo_bonus $args > /tmp/philo_bonus_output 2>&1
        exit_code=$?
        if [ $exit_code -eq 0 ]; then
            # Programa terminou normalmente (possivelmente por número de refeições)
            echo -e "${GREEN}✅ PASSED - Ended normally${NC}"
            return 0
        elif [ $exit_code -eq 124 ]; then
            # Timeout - ninguém morreu
            echo -e "${GREEN}✅ PASSED - No deaths${NC}"
            return 0
        else
            # Alguém morreu ou erro
            if grep -q "died" /tmp/philo_bonus_output; then
                echo -e "${RED}❌ FAILED - Unexpected death${NC}"
                cat /tmp/philo_bonus_output | grep "died" | head -1
            else
                echo -e "${RED}❌ FAILED - Program error${NC}"
                cat /tmp/philo_bonus_output | tail -5
            fi
            return 1
        fi
    fi
}

# Função principal
main() {
    print_header
    
    # Verifica se o executável existe
    if [ ! -f "./philo_bonus" ]; then
        echo -e "${RED}❌ philo_bonus não encontrado! Compile primeiro.${NC}"
        exit 1
    fi
    
    passed=0
    total=10
    
    # Teste 1: 1 filósofo (deve morrer)
    test_case 1 "1 philosopher (should die)" "1 200 200 200" 1 "0.3s" && ((passed++))
    
    # Teste 2: 5 filósofos, ninguém morre
    test_case 2 "5 philosophers, no death (5s)" "5 800 200 200" 0 "5s" && ((passed++))
    
    # Teste 3: 4 filósofos, timing apertado
    test_case 3 "4 philosophers, tight timing (5s)" "4 410 200 200" 0 "5s" && ((passed++))
    
    # Teste 4: 4 filósofos, deve morrer
    test_case 4 "4 philosophers, should die" "4 310 200 100" 1 "0.4s" && ((passed++))
    
    # Teste 5: 5 filósofos, 3 refeições
    test_case 5 "5 philosophers, 3 meals" "5 800 200 200 3" 0 "10s" && ((passed++))
    
    # Teste 6: 100 filósofos
    test_case 6 "100 philosophers (5s)" "100 800 200 200" 0 "5s" && ((passed++))
    
    # Teste 7: 200 filósofos  
    test_case 7 "200 philosophers (5s)" "200 800 200 200" 0 "5s" && ((passed++))
    
    # Teste 8: Argumentos inválidos
    echo -n "[8/10] Test: Invalid arguments (negative) "
    ./philo_bonus "4 -5 200 200" 2>/dev/null
    if [ $? -ne 0 ]; then
        echo -e "${GREEN}✅ PASSED - Error message shown${NC}"
        ((passed++))
    else
        echo -e "${RED}❌ FAILED - Should show error${NC}"
    fi
    
    # Teste 9: Precisão do timing de morte
    echo -n "[9/10] Test: Death timing precision "
    timeout 0.4s ./philo_bonus "1 200 200 200" > /tmp/philo_bonus_timing 2>&1
    death_time=$(grep "died" /tmp/philo_bonus_timing | awk '{print $1}')
    if [ -n "$death_time" ] && [ "$death_time" -ge 190 ] && [ "$death_time" -le 210 ]; then
        echo -e "${GREEN}✅ PASSED - Death at ${death_time}ms (expected ~200ms)${NC}"
        ((passed++))
    else
        echo -e "${RED}❌ FAILED - Death at ${death_time}ms (expected ~200ms)${NC}"
    fi
    
    # Teste 10: Morte rápida
    test_case 10 "Quick death" "2 200 200 200" 1 "0.3s" && ((passed++))
    
    # Resultados finais
    echo
    echo -e "${BLUE}╔════════════════════════════════════════════╗"
    echo "║              FINAL RESULTS                 ║"
    echo "╚════════════════════════════════════════════╝${NC}"
    echo
    echo "Total tests: $total"
    echo -e "Passed: ${GREEN}$passed${NC}"
    echo -e "Failed: ${RED}$((total - passed))${NC}"
    echo
    
    if [ $passed -eq $total ]; then
        echo -e "${GREEN}╔════════════════════════════════════════════╗"
        echo "║        🎉 ALL TESTS PASSED! 🎉            ║"
        echo "╚════════════════════════════════════════════╝${NC}"
    else
        echo -e "${YELLOW}⚠️  Some tests failed. Review the output above.${NC}"
    fi
    
    # Limpeza
    rm -f /tmp/philo_bonus_output /tmp/philo_bonus_timing
}

# Executa a função principal
main