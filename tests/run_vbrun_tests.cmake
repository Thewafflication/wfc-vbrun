# Verifies the VBRUN DLL against the retained MSVBVM60 reference.
# Pass -DEVIDENCE=<inventory JSON> or -DREQUIREMENTS=<requirements directory>
# with -DTESTER=<vbrun_tests>, -DDLL=<msvbvm60.dll>, and -DWORK=<dir>.
file(MAKE_DIRECTORY "${WORK}")
set(csv "")
if(DEFINED EVIDENCE)
  file(READ "${EVIDENCE}" json)
  string(JSON exports GET "${json}" exportDirectory exports)
  string(JSON count LENGTH "${exports}")
  math(EXPR last "${count} - 1")
  foreach(index RANGE ${last})
    string(JSON present GET "${exports}" ${index} present)
    if(present)
      string(JSON ordinal GET "${exports}" ${index} ordinal)
      string(JSON name GET "${exports}" ${index} name)
      string(APPEND csv "${ordinal},${name}\n")
    endif()
  endforeach()
elseif(DEFINED REQUIREMENTS)
  file(GLOB contracts "${REQUIREMENTS}/req-000[2-6]-*.md")
  list(LENGTH contracts contract_count)
  if(NOT contract_count EQUAL 5)
    message(FATAL_ERROR "Expected the five VBRUN export contract documents")
  endif()
  set(row_pattern [=[^[|] ([0-9]+) [|] `([A-Za-z0-9_]+)` [|]]=])
  foreach(contract IN LISTS contracts)
    file(STRINGS "${contract}" rows REGEX "${row_pattern}")
    if(NOT rows)
      message(FATAL_ERROR "No reference exports in ${contract}")
    endif()
    foreach(row IN LISTS rows)
      string(REGEX MATCH "${row_pattern}" entry "${row}")
      string(APPEND csv "${CMAKE_MATCH_1},${CMAKE_MATCH_2}\n")
    endforeach()
  endforeach()
else()
  message(FATAL_ERROR "Pass EVIDENCE or REQUIREMENTS for the export layout")
endif()
file(WRITE "${WORK}/exports.csv" "${csv}")

function(run_step label expected_result)
  execute_process(
    COMMAND "${TESTER}" ${ARGN}
    RESULT_VARIABLE result
    OUTPUT_VARIABLE out
    ERROR_VARIABLE err
  )
  if(NOT result EQUAL ${expected_result})
    message(
      FATAL_ERROR
      "${label}: exit ${result}, expected ${expected_result}\n${out}${err}"
    )
  endif()
  set(step_output "${out}${err}" PARENT_SCOPE)
endfunction()

run_step("layout" 0 layout "${DLL}" "${WORK}/exports.csv")
run_step("load" 0 load "${DLL}")
# Every export is implemented; the p-code entry, which needs an engine WFC
# does not have, stops the process with a diagnostic and 0x5642.
run_step("p-code" 22082 call "${DLL}" "ProcCallEngine")
set(pcode_pattern "p-code \\(ProcCallEngine\\) is not supported")
if(NOT step_output MATCHES "${pcode_pattern}")
  message(FATAL_ERROR "p-code diagnostic missing: ${step_output}")
endif()
